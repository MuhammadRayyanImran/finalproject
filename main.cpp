#include <iostream>
#include <windows.h>
#include <conio.h>
#include <cstdlib>
#include <ctime>
using namespace std;

void color(int c) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

int main() {
    srand(time(0));

    const int H = 17;
    const int W = 32;
    const int MAX = 450;

    int state = 0; // 0 = menu, 1 = playing, 2 = game over
    bool run = true;

    while (run) {
        if (state == 0) {
            system("cls");
            color(11);
            cout << "--- SNAKE GAME ---\n\n";
            color(7);
            cout << "Move: W/A/S/D or U/L/D/R or Arrow keys\n";
            cout << "Eat '*' for +10 score\n";
            cout << "Don't hit '#' or 'o'\n\n";
            cout << "Enter = Start | Q = Quit\n";

            while (state == 0 && run) {
                if (_kbhit()) {
                    char k = _getch();
                    if (k == 13 || k == ' ') state = 1;
                    else if (k == 'q' || k == 'Q') run = false;
                }
                Sleep(50);
            }
        }
        else if (state == 1) {
            char grid[H][W];
            int score = 0;
            int len = 3;
            int speed = 1;

            int sx[MAX], sy[MAX];
            int tail = 0, head = 2;
            sx[0] = 8; sy[0] = 8;
            sx[1] = 9; sy[1] = 8;
            sx[2] = 10; sy[2] = 8;

            int fx = 15, fy = 8;
            char dir = 'R';

            system("cls");

            while (state == 1) {
                if (_kbhit()) {
                    char ch = _getch();
                    if (ch == 0 || ch == -32 || ch == 224) {
                        if (_kbhit()) {
                            char ar = _getch();
                            if (ar == 72 && dir != 'D') dir = 'U';
                            else if (ar == 80 && dir != 'U') dir = 'D';
                            else if (ar == 75 && dir != 'R') dir = 'L';
                            else if (ar == 77 && dir != 'L') dir = 'R';
                        }
                    } else {
                        if ((ch == 'w' || ch == 'W' || ch == 'u' || ch == 'U') && dir != 'D') dir = 'U';
                        else if ((ch == 's' || ch == 'S') && dir != 'U') dir = 'D';
                        else if ((ch == 'a' || ch == 'A' || ch == 'l' || ch == 'L') && dir != 'R') dir = 'L';
                        else if ((ch == 'd' || ch == 'D' || ch == 'r' || ch == 'R') && dir != 'L') dir = 'R';
                    }
                }

                for (int i = 0; i < H; i++) {
                    for (int j = 0; j < W; j++) {
                        if (i == 0 || i == H - 1 || j == 0 || j == W - 1)
                            grid[i][j] = '#';
                        else
                            grid[i][j] = ' ';
                    }
                }

                grid[fy][fx] = '*';

                int nx = sx[head];
                int ny = sy[head];
                if (dir == 'R') nx++;
                else if (dir == 'L') nx--;
                else if (dir == 'U') ny--;
                else if (dir == 'D') ny++;

                if (nx <= 0 || nx >= W - 1 || ny <= 0 || ny >= H - 1) {
                    state = 2;
                    break;
                }

                int p = tail;
                while (true) {
                    if (sx[p] == nx && sy[p] == ny) {
                        state = 2;
                        break;
                    }
                    if (p == head) break;
                    p = (p + 1) % MAX;
                }
                if (state == 2) break;

                bool eat = (nx == fx && ny == fy);
                head = (head + 1) % MAX;
                sx[head] = nx;
                sy[head] = ny;

                if (eat) {
                    score += 10;
                    len++;
                    speed = 1 + score / 30;

                    while (true) {
                        int tx = 1 + rand() % (W - 2);
                        int ty = 1 + rand() % (H - 2);
                        bool hitSnake = false;

                        int k = tail;
                        while (true) {
                            if (sx[k] == tx && sy[k] == ty) {
                                hitSnake = true;
                                break;
                            }
                            if (k == head) break;
                            k = (k + 1) % MAX;
                        }

                        if (!hitSnake) {
                            fx = tx;
                            fy = ty;
                            break;
                        }
                    }
                } else {
                    tail = (tail + 1) % MAX;
                }

                int idx = tail;
                while (true) {
                    if (idx == head) {
                        grid[sy[idx]][sx[idx]] = '@';
                        break;
                    }
                    grid[sy[idx]][sx[idx]] = 'o';
                    idx = (idx + 1) % MAX;
                }

                COORD c = {0, 0};
                SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);

                for (int i = 0; i < H; i++) {
                    for (int j = 0; j < W; j++) {
                        char ch = grid[i][j];
                        if (ch == '#') color(11);
                        else if (ch == '*') color(14);
                        else if (ch == '@') color(10);
                        else if (ch == 'o') color(2);
                        else color(7);
                        cout << ch;
                    }
                    color(7);
                    cout << " \n";
                }

                color(15);
                cout << "Score: " << score << " | Length: " << len << " | Speed: " << speed << "     \n" << flush;
                color(7);

                int ms = 150 - (speed - 1) * 15;
                if (ms < 40) ms = 40;
                Sleep(ms);
            }

            if (state == 2) {
                system("cls");
                color(12);
                cout << "GAME OVER\n\n";
                color(7);
                cout << "Score: " << score << "\n";
                cout << "Length: " << len << "\n\n";
                cout << "R = Play Again | M = Menu | Q = Quit\n";

                while (state == 2 && run) {
                    if (_kbhit()) {
                        char k = _getch();
                        if (k == 'r' || k == 'R') state = 1;
                        else if (k == 'm' || k == 'M') state = 0;
                        else if (k == 'q' || k == 'Q') run = false;
                    }
                    Sleep(50);
                }
            }
        }
    }

    color(7);
    return 0;
}