#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#include <atomic>
#include <mutex>
#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#else
#include <unistd.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <fcntl.h>
#endif

using namespace std;

// Matrix characters
const string chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789@#$%^&*";

// Column structure with smoother timing
struct Column {
    int headPos;
    int length;
    float speed;        // Fractional speed for smoothness
    float counter;      // Fractional counter
    char lastChar;      // Persistent characters
};

// Global atomic terminal size for thread safety
atomic<int> g_width{80}, g_height{24};

// Smooth random character (less jitter)
char smoothRandomChar(const char prev) {
    int idx = rand() % chars.size();
    if (rand() % 3 == 0 && prev != ' ') {
        idx = chars.find(prev);
        if (idx != string::npos && rand() % 4 != 0) idx = (idx + 1 + rand() % 3) % chars.size();
    }
    return chars[idx];
}

// Thread-safe terminal size
void getTerminalSize(int &width, int &height) {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
        width = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        height = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    }
#else
    struct winsize w;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0) {
        width = w.ws_col;
        height = w.ws_row;
    }
#endif
    g_width = width;
    g_height = height;
}

// Hide cursor + smooth ANSI setup (Linux/Mac)
void setupTerminal() {
#ifndef _WIN32
    cout << "\033[?25l"  // Hide cursor
         << "\033[?1049h"; // Alternate screen buffer
#endif
}

// Restore terminal
void restoreTerminal() {
#ifndef _WIN32
    cout << "\033[?1049l" // Restore screen buffer
         << "\033[?25h";  // Show cursor
    cout.flush();
#endif
}

// Smooth double buffering
class ScreenBuffer {
    vector<vector<pair<char, float>>> buffer1, buffer2;
    vector<vector<pair<char, float>>> *current, *next;
    mutex mtx;
    
public:
    ScreenBuffer(int height, int width) {
        buffer1.assign(height, vector<pair<char,float>>(width, {' ', 0.0f}));
        buffer2.assign(height, vector<pair<char,float>>(width, {' ', 0.0f}));
        current = &buffer1;
        next = &buffer2;
    }
    
    void resize(int height, int width) {
        lock_guard<mutex> lock(mtx);
        buffer1.assign(height, vector<pair<char,float>>(width, {' ', 0.0f}));
        buffer2.assign(height, vector<pair<char,float>>(width, {' ', 0.0f}));
        current = &buffer1;
        next = &buffer2;
    }
    
    void swap() {
        lock_guard<mutex> lock(mtx);
        swap(current, next);
    }
    
    void update(int x, int y, char ch, float brightness) {
        lock_guard<mutex> lock(mtx);
        if (y >= 0 && y < current->size() && x >= 0 && x < (*current)[0].size()) {
            (*current)[y][x] = {ch, brightness};
        }
    }
    
    void fade() {
        lock_guard<mutex> lock(mtx);
        for (auto& row : *current) {
            for (auto& cell : row) {
                if (cell.second > 0.1f) {
                    cell.second *= 0.92f;  // Smooth exponential decay
                } else {
                    cell.second = 0.0f;
                    cell.first = ' ';
                }
            }
        }
    }
    
    void render() {
        lock_guard<mutex> lock(mtx);
        for (int y = 0; y < current->size(); ++y) {
            for (int x = 0; x < (*current)[y].size(); ++x) {
                float b = (*current)[y][x].second;
                if (b > 0.1f) {
                    int shade = 22 + static_cast<int>(60 * b);  // Smooth 22-82 green gradient
                    printf("\033[38;5;%dm%c", shade, (*current)[y][x].first);
                } else {
                    putchar(' ');
                }
            }
            cout << '\n';
        }
    }
};

int main() {
    srand(time(nullptr) ^ clock());
    
    // Setup
    setupTerminal();
    atexit(restoreTerminal);
    
    int WIDTH = 80, HEIGHT = 24;
    getTerminalSize(WIDTH, HEIGHT);
    
    ScreenBuffer screen(HEIGHT, WIDTH);
    vector<Column> columns(WIDTH);
    
    // Initialize columns with smoother properties
    for (int i = 0; i < WIDTH; i++) {
        columns[i].headPos = rand() % HEIGHT;
        columns[i].length = 8 + rand() % 8;
        columns[i].speed = 0.8f + (rand() % 40) / 100.0f;  // 0.8-1.2 smooth speed
        columns[i].counter = 0.0f;
        columns[i].lastChar = randomChar();
    }
    
    auto lastTime = chrono::high_resolution_clock::now();
    
    while (true) {
        auto now = chrono::high_resolution_clock::now();
        float deltaTime = chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        
        // Dynamic resize
        int newW = g_width, newH = g_height;
        if (newW != WIDTH || newH != HEIGHT) {
            WIDTH = newW; HEIGHT = newH;
            screen.resize(HEIGHT, WIDTH);
            columns.resize(WIDTH);
            for (int i = WIDTH - columns.size(); i > 0; i--) {
                columns.emplace_back();
                columns.back().headPos = rand() % HEIGHT;
                columns.back().length = 8 + rand() % 8;
                columns.back().speed = 0.8f + (rand() % 40) / 100.0f;
                columns.back().counter = 0.0f;
            }
        }
        
        // Update columns with time-based smoothing
        for (int x = 0; x < WIDTH; x++) {
            Column &col = columns[x];
            col.counter += col.speed * deltaTime * 20.0f;  // Frame-rate independent
            
            if (col.counter >= 1.0f) {
                col.counter = 0.0f;
                col.headPos = (col.headPos + 1) % (HEIGHT + col.length);
                
                // Occasional reset for variety
                if (rand() % 200 == 0) {
                    col.length = 8 + rand() % 8;
                    col.speed = 0.8f + (rand() % 40) / 100.0f;
                }
            }
            
            // Draw head with full brightness
            int headY = col.headPos % HEIGHT;
            screen.update(x, headY, smoothRandomChar(col.lastChar), 1.0f);
            col.lastChar = screen.update(x, headY, col.lastChar, 1.0f);  // Update last char
            
            // Draw trail
            for (int trail = 1; trail < col.length && trail < HEIGHT; trail++) {
                int trailY = (col.headPos - trail + HEIGHT * 2) % HEIGHT;
                float trailBright = 1.0f - (trail / float(col.length)) * 0.7f;
                screen.update(x, trailY, col.lastChar, trailBright);
            }
        }
        
        // Smooth fade entire screen
        screen.fade();
        
        // Triple buffering technique: clear + draw + swap
        cout << "\033[2J\033[H\033[?25l";  // Clear + home + hide cursor
        
        screen.render();
        cout << "\033[0m";  // Reset colors
        
        // Fixed 60 FPS for smoothness
        this_thread::sleep_for(chrono::milliseconds(16));
    }
    
    return 0;
}
