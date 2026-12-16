#include<iostream>
#include<conio.h>
#include<windows.h>
#include<cstdlib>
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

// Reads a number. Returns 0 if the user types something else.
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

int main()
{
    const int height = 20;
    const int width = 20;
    bool playAgain = false;

    srand((unsigned int)time(0));

    while (true)
    {
        if (!playAgain)
        {
            system("cls");
            cout << "============================" << endl;
            cout << "        SNAKE GAME" << endl;
            cout << "============================" << endl;
            cout << "1. Start Game " << endl;
            cout << "2. Instructions" << endl;
            cout << "3. Exit" << endl;
            cout << "Enter your choice: ";

            int choice = readNumber();

            if (choice == 2)
            {
                system("cls");
                cout << "========== INSTRUCTIONS ==========" << endl;
                cout << "Use W A S D to move." << endl;
                cout << "Press Q to return to Main Menu." << endl;
                cout << "Eat food (*) to increase your score." << endl;
                cout << "Avoid walls and your own body." << endl;
                cout << "\nPress any key to return to menu...";
                (void)_getch();
                continue;
            }

            if (choice == 3)
                break;

            if (choice != 1)
            {
                cout << "Invalid choice!" << endl;
                Sleep(1000);
                continue;
            }
        }

        playAgain = false;

        // Snake starting position (X = row, Y = column)
        int snakeX[100] = { 8, 8, 8 };
        int snakeY[100] = { 9, 10, 11 };
        int length = 3;
        int score = 0;
        int foodX = 4;
        int foodY = 5;
        char direction = 'a';
        bool quitGame = false;
        system("cls");

        // Draw the walls only once
        for (int i = 0; i < height; i++)
        {
            for (int j = 0; j < width; j++)
            {
                if (i == 0 || i == height - 1 || j == 0 || j == width - 1)
                    cout << "# ";
                else
                    cout << "  ";
            }
            cout << endl;
        }

        // Draw the starting snake and food (gotoxy takes column, then row)
        gotoxy(snakeY[0] * 2, snakeX[0]);
        cout << "@ ";
        for (int i = 1; i < length; i++)
        {
            gotoxy(snakeY[i] * 2, snakeX[i]);
            cout << "o ";
        }
        gotoxy(foodY * 2, foodX);
        cout << "* ";

        // Game loop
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

            // Wall collision
            if (newX == 0 || newX == height - 1 || newY == 0 || newY == width - 1)
                break;

            bool eatingFood = (newX == foodX && newY == foodY);
            bool grow = eatingFood && length < 100;

            // Self collision (the tail moves away unless the snake grows)
            int checkLength = grow ? length : length - 1;
            bool collision = false;

            for (int i = 0; i < checkLength; i++)
            {
                if (newX == snakeX[i] && newY == snakeY[i])
                    collision = true;
            }

            if (collision)
                break;

            if (eatingFood)
                score += 10;

            if (grow)
                length++;

            // Erase the tail if the snake is not growing
            if (!grow)
            {
                gotoxy(snakeY[length - 1] * 2, snakeX[length - 1]);
                cout << "  ";
            }

            // Move the snake
            for (int i = length - 1; i > 0; i--)
            {
                snakeX[i] = snakeX[i - 1];
                snakeY[i] = snakeY[i - 1];
            }

            snakeX[0] = newX;
            snakeY[0] = newY;

            // Old head becomes body, then draw the new head
            gotoxy(snakeY[1] * 2, snakeX[1]);
            cout << "o ";
            gotoxy(snakeY[0] * 2, snakeX[0]);
            cout << "@ ";

            // Place new food away from the snake
            if (eatingFood)
            {
                bool onSnake;
                do
                {
                    foodX = 1 + rand() % (height - 2);
                    foodY = 1 + rand() % (width - 2);
                    onSnake = false;

                    for (int i = 0; i < length; i++)
                    {
                        if (snakeX[i] == foodX && snakeY[i] == foodY)
                            onSnake = true;
                    }
                } while (onSnake);

                gotoxy(foodY * 2, foodX);
                cout << "* ";
            }

            // Show the score below the board
            gotoxy(0, height);
            cout << "Score: " << score << " | Length: " << length << flush;

            Sleep(150);
        } // Game loop ends here

        if (quitGame)
            continue;

        // Remove extra key presses left from the game
        while (_kbhit())
            (void)_getch();

        system("cls");
        cout << "==================================" << endl;
        cout << "           GAME OVER " << endl;
        cout << "==================================" << endl;
        cout << "Final Score: " << score << endl;
        cout << "Final Length: " << length << endl;
        cout << "\n1. Play Again" << endl;
        cout << "2. Main Menu" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";

        int option = readNumber();

        if (option == 1)
            playAgain = true;
        else if (option == 3)
            break;
        else if (option != 2)
        {
            cout << "Invalid choice! Returning to Main Menu." << endl;
            Sleep(1000);
        }
    }

    cout << "Thanks for playing! :)" << endl;
    return 0;
}
