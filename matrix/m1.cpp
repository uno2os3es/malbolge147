#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <thread>
#include <chrono>

using namespace std;

// Screen dimensions
const int WIDTH = 80;
const int HEIGHT = 25;

// Generate a random ASCII character for the Matrix effect
char randomChar() {
    const char chars[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789@#$%^&*";
    return chars[rand() % (sizeof(chars) - 1)];
}

int main() {
    srand(time(0));

    // Track the "falling position" of each column
    vector<int> columnPos(WIDTH, 0);

    while (true) {
        system("cls");  // clear the console (Windows)
        
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (columnPos[x] == y) {
                    cout << randomChar();
                } else {
                    cout << " ";
                }
            }
            cout << endl;
        }

        // Update positions
        for (int i = 0; i < WIDTH; i++) {
            columnPos[i]++;
            if (columnPos[i] > HEIGHT) {
                columnPos[i] = 0;
            }
        }

        // Slow down the effect
        this_thread::sleep_for(chrono::milliseconds(100));
    }

    return 0;
}