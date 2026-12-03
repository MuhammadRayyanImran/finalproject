#include <iostream>
using namespace std;

int main() {
    const int height = 17; 
    const int width = 32; 
    char grid[height][width];

    int score = 0;
    int length = 3;
    int speed = 1;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (i == 0 || i == height - 1 || j == 0 || j == width - 1) {
                grid[i][j] = '#';
            } else {
                grid[i][j] = ' ';
            }
        }
    }
    int FoodX = 5;
    int FoodY = 5;
    grid [FoodY][FoodX] = '*';
    grid [8][8] = '@';
    grid [8][9] = 'O';
    grid [8][10] = 'O';
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            cout << grid[i][j];
        }
        cout << endl;
    }
    cout << "Score: " << score
         << " | Length: " << length
         << " | Speed: " << speed << endl;

    return 0;
}


