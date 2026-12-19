#include<iostream>
#include<conio.h>
#include<windows.h>
#include<cstdlib>
#include<fstream>
#include<string>
#include<ctime>
#include<cctype>
using namespace std;

void gotoxy(int x, int y)
{
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

int readNumber()
{
    int number = 0;
    cin >> number;
    if (cin.fail())
    {
        cin.clear();
        number = 0;
    }
    cin.ignore(1000, '\n');
    return number;
}
void wrapAround(int &x, int &y, int height, int width)
{
    if (x <= 0) x = height - 2;
    else if (x >= height - 1) x = 1;

    if (y <= 0) y = width - 2;
    else if (y >= width - 1) y = 1;
}


int main()
{
    const int height = 20;
    const int width = 32;
    bool playAgain = false;
    int level = 1;
    int score = 0;
    int length = 3;
    int speed = 150;

    srand((unsigned int)time(0));

    while (true)
    {
        if (!playAgain)
        {
            system("cls");
            cout << "==============================" << endl;
            cout << "        SNAKE GAME" << endl;
            cout << "==============================" << endl;
            cout << "1. Start Game  " << endl;
            cout << "2. Instructions " << endl;
            cout << "3. High Scores " << endl;
            cout << "4. Exit " << endl;
            cout << "Enter your choice: ";
            int choice = readNumber();
            if (choice == 2)
            {
                system("cls");
                cout << "========== INSTRUCTIONS ==========" << endl;
                cout << "-->Use W A S D to move." << endl;
                cout << "-->Press Q to return to Main Menu." << endl;
                cout << "-->Eat food (*) to increase your score." << endl;
                cout << "-->Avoid walls and your own body." << endl;
                cout << "-->Press P to Pause the game." << endl;
                cout <<"        "<<endl;
                cout << "\nPress any key to return to menu...";
                (void)_getch();
                continue;
            }
            if (choice == 3)
            {
                system("cls");
                cout << "========== HIGH SCORES ==========" << endl;
                int lastScore =999999;    
                int lastLine = 0;          
                int shown = 0;        
                for (int rank = 1; rank <= 5; rank++)
                {
                    int bestScore = -1;
                    int bestLine = 0;
                    int bestLevel = 0;
                    int bestLength = 0;
                    string bestName = "";
                    int lineNo = 0;
                    string name;
                    int score, level, length;

                    ifstream file("highscore.txt");
                    while (file >> name >> score >> level >> length)
                    {
                        lineNo++;
                        bool allowed = (score < lastScore) || (score == lastScore && lineNo > lastLine);

                        if (allowed && score > bestScore)
                        {
                            bestScore = score;
                            bestLine = lineNo;
                            bestName = name;
                            bestLevel = level;
                            bestLength = length;
                        }
                    }
                    file.close();

                    if (bestScore == -1)
                        break;           

                    cout << rank << ". " << bestName << " | Score: " << bestScore
                         << " | Level: " << bestLevel << " | Length: " << bestLength << endl;

                    lastScore = bestScore;
                    lastLine = bestLine;
                    shown++;
                }

                if (shown == 0)
                    cout << "No scores yet." << endl;

                cout << "\nPress any key to return to menu...";
                (void)_getch();
                continue;
            }
            if (choice == 4)
                break;
            if (choice != 1)
            {
                cout << "Invalid choice!" << endl;
                Sleep(1000);
                continue;
            }
            level = 1;
            score = 0;
            length = 3;
            speed = 150;
        }
        playAgain = false;
        int snakeX[100] = { 8, 8, 8 };
        int snakeY[100] = { 9, 10, 11 };
        for (int i = 0; i < length; i++)
               {
                  snakeX[i] = 8;
                  snakeY[i] = 9 + i;
            }
        int foodeaten = 0;
        int foodX = 4;
        int foodY = 5;
        int specialX = -1, specialY = -1;
        int specialTimer = 0;
        char direction = 'a';
        bool quitGame = false;
        system("cls");
        char grid[20][32];
        string fileName = "level1.txt";
        if (level == 2) fileName = "level2.txt";
        if (level == 3) fileName = "level3.txt";
        ifstream file(fileName);
        if (!file.is_open())
        {
            system("cls");
            cout << "Error: " << fileName << " not found!" << endl;
            Sleep(2000);
            continue;
        }
        for (int i = 0; i < height; i++)
        {
            for (int j = 0; j < width; j++)
            {
                file >> grid[i][j];
                if (grid[i][j] == '.' || grid[i][j] == 'O')
                    grid[i][j] = ' ';
            }
        }
        file.close();

        system("cls");
        gotoxy(0, 0);
        for (int i = 0; i < height; i++)
        {
            for (int j = 0; j < width; j++)
                cout << grid[i][j] << " ";
            cout << endl;
        }

        gotoxy(snakeY[0] * 2, snakeX[0]);
        cout << "@ ";
        for (int i = 1; i < length; i++)
        {
            gotoxy(snakeY[i] * 2, snakeX[i]);
            cout << "o ";
        }
        gotoxy(foodY * 2, foodX);
        cout << "* ";

        
        while (true)
        {
            if (_kbhit())
            {
                char key = tolower(_getch());

                if (key == 'q')
                {
                    quitGame = true;
                    break;
                }
                if (key == 'p')
                {
                    gotoxy(0, height + 1);
                    cout << "PAUSED - Press P to resume..." << flush;
                    while (true)
                    {
                        if (_kbhit() && tolower(_getch()) == 'p')
                            break;
                        Sleep(50);
                    }
                    gotoxy(0, height + 1);
                    cout << "                                   " << flush;
                }
                if (key == 'w' && direction != 's') direction = 'w';
                if (key == 's' && direction != 'w') direction = 's';
                if (key == 'a' && direction != 'd') direction = 'a';
                if (key == 'd' && direction != 'a') direction = 'd';
            }

            int newX = snakeX[0];
            int newY = snakeY[0];
            if (direction == 'w') newX--;
            if (direction == 's') newX++;
            if (direction == 'a') newY--;
            if (direction == 'd') newY++;
          wrapAround(newX, newY, height, width);
                   if (grid[newX][newY] == 'X')
                       break;
            bool eatingFood = (newX == foodX && newY == foodY);
            bool grow = eatingFood && length < 100;
            int checkLength = grow ? length : length - 1;
            bool collision = false;
            for (int i = 0; i < checkLength; i++) {
                if (newX == snakeX[i] && newY == snakeY[i])
                {
                    collision = true;
                break;
            }
            }
            if (collision)
                break;
            if (eatingFood)
            {
                score += 10;
                foodeaten++;
                if(foodeaten % 5 == 0 && speed > 50)
                    speed -= 10;
                    if (foodeaten % 3 == 0)
                    {
                         specialX = 1 + rand() % (height - 2);
                         specialY = 1 + rand() % (width - 2);
                         specialTimer = 50;
                         gotoxy(specialY * 2, specialX);
                         cout << "$ ";
                    }
                if (foodeaten>= 5 && level == 1)
                {
                    level = 2;
                    playAgain = true;
                    break;
                }
                if (foodeaten >= 5 && level == 2)
                {
                    level = 3;
                    playAgain = true;
                    break;
                }

                     }
            if (grow)
                length++;
            if (!grow)
            {
                gotoxy(snakeY[length - 1] * 2, snakeX[length - 1]);
                cout << "  ";
            }
            for (int i = length - 1; i > 0; i--)
            {
                snakeX[i] = snakeX[i - 1];
                snakeY[i] = snakeY[i - 1];
            }
            snakeX[0] = newX;
            if (specialTimer > 0)
{
    if (newX == specialX && newY == specialY)
    {
        score += 50;
        specialTimer = 0;
    }
    else
    {
        specialTimer--;
        if (specialTimer == 0)
        {
            gotoxy(specialY * 2, specialX);
            cout << "  ";
        }
    }
}
            snakeY[0] = newY;
            gotoxy(snakeY[1] * 2, snakeX[1]);
            cout << "o ";
            gotoxy(snakeY[0] * 2, snakeX[0]);
            cout << "@ ";

            if (eatingFood)
            {
                bool onSnake;
                do
                {
                    foodX = 1 + rand() % (height - 2);
                    foodY = 1 + rand() % (width - 2);
                    onSnake = (grid[foodX][foodY] == '#' || grid[foodX][foodY] == 'X');
                    for (int i = 0; i < length; i++)
                    {
                        if (snakeX[i] == foodX && snakeY[i] == foodY)
                            onSnake = true;
                    }
                } while (onSnake);
                gotoxy(foodY * 2, foodX);
                cout << "* ";
            }

            gotoxy(0, height);
            cout << "Score: " << score << " | Level: " << level << " | Length: " << length << " | Speed: " << speed << "  " << flush;
            Sleep(speed);
        }

        if (quitGame)
            continue;
            if (playAgain)
            continue;
        while (_kbhit())
            (void)_getch();
        system("cls");
        cout << "==================================" << endl;
        cout << "           GAME OVER " << endl;
        cout << "==================================" << endl;
        cout << "Final Score: " << score << endl;
        cout << "Final Length: " << length << endl;
        if (score > 0)
        {
            cout << "\nEnter your name (no spaces): ";
            string name;
            cin >> name;
            cin.ignore(1000, '\n');

            ofstream file("highscore.txt", ios::app);              file << name << " " << score << " " << level << " " << length << endl;
            file.close();
        }
        cout << "\n1. Play Again" << endl;
        cout << "2. Main Menu" << endl;
        cout << "3. High Scores" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";

        int option = readNumber();

        if (option == 1)
        {
            playAgain = true;
            level = 1;
            score = 0;
            length = 3;
            speed = 150;
        }
        else if (option == 3)
        {
            system("cls");
            cout << "==================================" << endl;
            cout << "           HIGH SCORES " << endl;
            cout << "==================================" << endl;
            ifstream file("highscore.txt");
            if (file.is_open())
            {
                string name;
                int score, level, length;
                while (file >> name >> score >> level >> length)
                {
                    cout <<"Name:"<< name << " " <<"Score: " << score << " " <<"Level: " << level << " "<<"Length: " << length << endl;
                }
                file.close();
            }
            else
            {
                cout << "No high scores available." << endl;
            }
            cout << "\nPress any key to return to the main menu...";
            _getch();
        }
        else if (option == 4)
            break;
        else if (option != 2)
        {
            cout << "Invalid choice! Returning to Main Menu." << endl;
            Sleep(1000);
        }
    }
    cout << "Tuwada shukriya khedan da!" << endl;
    return 0;
}