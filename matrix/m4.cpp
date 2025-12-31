#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>

using namespace std;

// Screen dimensions
const int WIDTH = 80;
const int HEIGHT = 25;

// Matrix characters
const string chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789@#$%^&*";

// Column structure
struct Column {
    int headPos;    // Current head position
    int length;     // Trail length
    int speed;      // Frames to wait before moving
    int counter;    // Frame counter
};

// Generate a random character
char randomChar() {
    return chars[rand() % chars.size()];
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

    // Initialize columns
    vector<Column> columns(WIDTH);
    for (int i = 0; i < WIDTH; i++) {
        columns[i].headPos = rand() % HEIGHT;
        columns[i].length = 5 + rand() % 10;
        columns[i].speed = 1 + rand() % 3;  // random speed
        columns[i].counter = 0;
    }

    // Screen buffer: pair<char, brightness>
    vector<vector<pair<char,int>>> screen(HEIGHT, vector<pair<char,int>>(WIDTH, {' ', 0}));

    while (true) {
        clearScreen();

        // Update each column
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

            // Set head
            int headY = col.headPos % HEIGHT;
            screen[headY][x] = {randomChar(), col.length};

            // Fade trail and add occasional glitches
            for (int y = 0; y < HEIGHT; y++) {
                if (screen[y][x].second > 0) {
                    screen[y][x].second--;
                    if (rand() % 50 == 0) {
                        screen[y][x].first = randomChar(); // glitch
                    }
                } else {
                    screen[y][x].first = ' ';
                }
            }
        }

        // Print screen
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                int brightness = screen[y][x].second;
                if (brightness > 0) {
                    int shade = (brightness > 3) ? 82 : 28; // bright or dim green
                    setColor(shade);
                    cout << screen[y][x].first;
                } else {
                    cout << ' ';
                }
            }
            cout << endl;
        }

        // Small delay for smooth animation
        this_thread::sleep_for(chrono::milliseconds(50));
    }

    return 0;
}