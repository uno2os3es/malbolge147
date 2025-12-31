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

// Matrix character set
const string chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789@#$%^&*";

// Column structure to hold falling characters
struct Column {
    int headPos;           // Current head position
    int length;            // Length of the trail
};

// Generate a random character
char randomChar() {
    return chars[rand() % chars.size()];
}

// Clear the screen using ANSI escape codes
void clearScreen() {
    cout << "\033[2J\033[H";
}

// Set text color (green shades)
void setColor(int color) {
    cout << "\033[38;5;" << color << "m";
}

int main() {
    srand(time(0));

    // Initialize columns
    vector<Column> columns(WIDTH);
    for (int i = 0; i < WIDTH; i++) {
        columns[i].headPos = rand() % HEIGHT;
        columns[i].length = 5 + rand() % 10; // random trail length
    }

    // Screen buffer
    vector<string> screen(HEIGHT, string(WIDTH, ' '));

    while (true) {
        clearScreen();

        // Update screen buffer
        for (int x = 0; x < WIDTH; x++) {
            Column &col = columns[x];
            for (int y = 0; y < HEIGHT; y++) {
                int diff = y - col.headPos;
                if (diff == 0) {
                    // Head is bright green
                    setColor(82);
                    screen[y][x] = randomChar();
                } else if (diff < 0 && -diff < col.length) {
                    // Trail is darker green
                    setColor(28);
                    screen[y][x] = randomChar();
                } else {
                    // Empty space
                    screen[y][x] = ' ';
                }
            }

            // Move head down
            col.headPos++;
            if (col.headPos >= HEIGHT + col.length) {
                col.headPos = 0;
                col.length = 5 + rand() % 10;
            }
        }

        // Print buffer
        for (auto &line : screen) {
            cout << line << endl;
        }

        // Small delay
        this_thread::sleep_for(chrono::milliseconds(100));
    }

    return 0;
}