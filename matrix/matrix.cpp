#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#include <sys/ioctl.h>
#endif

using namespace std;

// Matrix characters
const string chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789@#$%^&*";

// Column structure
struct Column {
    int headPos;
    int length;
    int speed;
    int counter;
};

// Random character generator
char randomChar() {
    return chars[rand() % chars.size()];
}

// Get terminal size dynamically
void getTerminalSize(int &width, int &height) {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    width = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    height = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    width = w.ws_col;
    height = w.ws_row;
#endif
}

// Clear screen using ANSI codes
void clearScreen() {
    cout << "\033[2J\033[H";
}

// Set text color (green shades)
void setColor(int shade) {
    cout << "\033[38;5;" << shade << "m";
}

int main() {
    srand(time(0));

    int WIDTH, HEIGHT;
    getTerminalSize(WIDTH, HEIGHT);

    vector<Column> columns(WIDTH);
    for (int i = 0; i < WIDTH; i++) {
        columns[i].headPos = rand() % HEIGHT;
        columns[i].length = 5 + rand() % 10;
        columns[i].speed = 1 + rand() % 3;
        columns[i].counter = 0;
    }

    // Screen buffer: pair<char, brightness>
    vector<vector<pair<char,int>>> screen(HEIGHT, vector<pair<char,int>>(WIDTH, {' ', 0}));

    while (true) {
        getTerminalSize(WIDTH, HEIGHT);
        screen.resize(HEIGHT, vector<pair<char,int>>(WIDTH, {' ',0}));
        columns.resize(WIDTH);

        clearScreen();

        // Update columns
        for (int x = 0; x < WIDTH; x++) {
            Column &col = columns[x];
            col.counter++;
            if (col.counter >= col.speed) {
                col.counter = 0;
                col.headPos++;
                if (col.headPos >= HEIGHT + col.length) {
                    col.headPos = 0;
                    col.length = 5 + rand() % 10;
                    col.speed = 1 + rand() % 3;
                }
            }

            int headY = col.headPos % HEIGHT;
            screen[headY][x] = {randomChar(), col.length};

            // Fade trail and add glitch effect
            for (int y = 0; y < HEIGHT; y++) {
                if (screen[y][x].second > 0) {
                    screen[y][x].second--;
                    if (rand() % 50 == 0) screen[y][x].first = randomChar();
                } else {
                    screen[y][x].first = ' ';
                }
            }
        }

        // Print buffer
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                int brightness = screen[y][x].second;
                if (brightness > 0) {
                    int shade = (brightness > 3) ? 82 : 28;
                    setColor(shade);
                    cout << screen[y][x].first;
                } else {
                    cout << ' ';
                }
            }
            cout << endl;
        }

        this_thread::sleep_for(chrono::milliseconds(50));
    }

    return 0;
}