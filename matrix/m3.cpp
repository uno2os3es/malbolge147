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
    int headPos;
    int length;
};

// Generate a random character
char randomChar() {
    return chars[rand() % chars.size()];
}

// Clear the screen using ANSI codes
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
    }

    // Screen buffer for characters and their brightness (0=off, 1=head, 2..n=trail)
    vector<vector<pair<char, int>>> screen(HEIGHT, vector<pair<char,int>>(WIDTH, {' ', 0}));

    while (true) {
        clearScreen();

        // Update columns
        for (int x = 0; x < WIDTH; x++) {
            Column &col = columns[x];

            // Add new head
            screen[col.headPos % HEIGHT][x] = {randomChar(), col.length};

            // Fade trail
            for (int y = 0; y < HEIGHT; y++) {
                if (screen[y][x].second > 0) {
                    screen[y][x].second--;
                } else {
                    screen[y][x].first = ' ';
                }
            }

            // Move head
            col.headPos++;
            if (col.headPos >= HEIGHT + col.length) {
                col.headPos = 0;
                col.length = 5 + rand() % 10;
            }
        }

        // Print screen buffer
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                int brightness = screen[y][x].second;
                if (brightness > 0) {
                    // Head is bright green, trail fades
                    int shade = 82; // bright green
                    if (brightness < 3) shade = 28; // dim green
                    setColor(shade);
                    cout << screen[y][x].first;
                } else {
                    cout << ' ';
                }
            }
            cout << endl;
        }

        // Delay for smooth animation
        this_thread::sleep_for(chrono::milliseconds(75));
    }

    return 0;
}