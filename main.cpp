#include <iostream>
#include <windows.h>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

int main() {
    srand(static_cast<unsigned int>(time(0)));

    const int height = 17;
    const int width = 32;
    char grid[height][width];

    int score = 0;
    int length = 3;
    int speed = 1;
    const int Max_L = 450;
    int snakeX[Max_L];
    int snakeY[Max_L];
    int tail = 0;
    int head = 2;

    snakeX[0] = 8;
    snakeY[0] = 8;
    snakeX[1] = 9;
    snakeY[1] = 8;
    snakeX[2] = 10;
    snakeY[2] = 8;

    int FoodX = 15;
    int FoodY = 8;
    char dir = 'R';
    bool gameOver = false;
    int frame = 0;

    while (!gameOver) {
        frame++;

        if (_kbhit()) {
            char ch = _getch();
            if ((ch == 'u' || ch == 'U') && dir != 'D') {
                dir = 'U';
            } else if ((ch == 'd' || ch == 'D') && dir != 'U') {
                dir = 'D';
            } else if ((ch == 'l' || ch == 'L') && dir != 'R') {
                dir = 'L';
            } else if ((ch == 'r' || ch == 'R') && dir != 'L') {
                dir = 'R';
            }
        }

        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if (i == 0 || i == height - 1 || j == 0 || j == width - 1) {
                    grid[i][j] = '#';
                } else {
                    grid[i][j] = ' ';
                }
            }
        }

        grid[FoodY][FoodX] = '*';

        int nextX = snakeX[head];
        int nextY = snakeY[head];

        if (dir == 'R') {
            nextX++;
        } else if (dir == 'L') {
            nextX--;
        } else if (dir == 'U') {
            nextY--;
        } else if (dir == 'D') {
            nextY++;
        }

        if (nextX <= 0 || nextX >= width - 1 || nextY <= 0 || nextY >= height - 1) {
            gameOver = true;
            break;
        }

        int checkIdx = tail;
        while (true) {
            if (snakeX[checkIdx] == nextX && snakeY[checkIdx] == nextY) {
                gameOver = true;
                break;
            }
            if (checkIdx == head) {
                break;
            }
            checkIdx = (checkIdx + 1) % Max_L;
        }
        if (gameOver) {
            break;
        }

        bool ateFood = (nextX == FoodX && nextY == FoodY);

        head = (head + 1) % Max_L;
        snakeX[head] = nextX;
        snakeY[head] = nextY;

        if (ateFood) {
            score += 10;
            length++;
            speed = 1 + (score / 30);
            FoodX = 1 + rand() % (width - 2);
            FoodY = 1 + rand() % (height - 2);
        } else {
            tail = (tail + 1) % Max_L;
        }

        int idx = tail;
        while (true) {
            if (idx == head) {
                grid[snakeY[idx]][snakeX[idx]] = '@';
                break;
            } else {
                grid[snakeY[idx]][snakeX[idx]] = 'o';
            }
            idx = (idx + 1) % Max_L;
        }

        COORD coord = {0, 0};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);

        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                cout << grid[i][j];
            }
            cout << " \n";
        }

        cout << "Score: " << score
             << " | Length: " << length
             << " | Speed: " << speed
             << " | Dir: " << dir
             << " | Frame: " << frame << "     \n" << flush;

        int delayMs = max(40, 150 - (speed - 1) * 15);
        Sleep(delayMs);
    }

    COORD endCoord = {0, static_cast<SHORT>(height + 2)};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), endCoord);
    cout << "Game Over! Final Score: " << score << " | Final Length: " << length << endl;
    return 0;
}