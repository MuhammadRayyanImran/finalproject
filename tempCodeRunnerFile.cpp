
#include<iostream>
#include<conio.h>
#include<windows.h>
#include<cstdlib>
#include<ctime>
using namespace std;

int main()
{
    int choice;
    int option;
    bool playagain = false;

    srand(time(0));

    while(true)
    {
        if(playagain == false)
        {
            system("cls");

            cout << "============================" << endl;
            cout << "        SNAKE GAME" << endl;
            cout << "============================" << endl;
            cout << "1. Start Game" << endl;
            cout << "2. Instructions" << endl;
            cout << "3. Exit" << endl;
            cout << "Enter your choice: ";
            cin >> choice;
        }

        if(choice == 2)
        {
            system("cls");

            cout << "========== INSTRUCTIONS ==========" << endl;
            cout << "Use W to move UP." << endl;
            cout << "Use S to move DOWN." << endl;
            cout << "Use A to move LEFT." << endl;
            cout << "Use D to move RIGHT." << endl;
            cout << "Press Q to return to Main Menu." << endl;
            cout << "Eat food (*) to increase your score." << endl;
            cout << "Avoid walls and your own body." << endl;

            cout << "\nPress any key to return to menu...";
            _getch();

            playagain = false;
            continue;
        }

        if(choice == 3)
        {
            cout << "Thanks for playing!" << endl;
            return 0;
        }

        if(choice != 1)
        {
            cout << "Invalid choice!" << endl;
            Sleep(1000);
            playagain = false;
            continue;
        }

        const int height = 17;
        const int width = 34;

        char board[height][width];

        for(int i=0; i<height; i++)
        {
            for(int j=0; j<width; j++)
            {
                if(i==0 || i==height-1 || j==0 || j==width-1)
                    board[i][j]='#';
                else
                    board[i][j]=' ';
            }
        }

        int X=8;
        int Y=7;

        int snakeX[100];
        int snakeY[100];

        int length=3;
        int score=0;

        snakeX[0]=8;
        snakeY[0]=7;

        snakeX[1]=8;
        snakeY[1]=8;

        snakeX[2]=8;
        snakeY[2]=9;

        int foodX=4;
        int foodY=5;

        board[foodX][foodY]='*';

        char direction='a';

        bool quitGame=false;

        while(true)
        {
            if(_kbhit())
            {
                char key=_getch();

                if(key=='q' || key=='Q')
                {
                    quitGame=true;
                    break;
                }

                if(key=='w' && direction!='s')
                    direction='w';

                if(key=='s' && direction!='w')
                    direction='s';

                if(key=='a' && direction!='d')
                    direction='a';

                if(key=='d' && direction!='a')
                    direction='d';
            }

            int newX=X;
            int newY=Y;

            if(direction=='w')
                newX--;

            if(direction=='s')
                newX++;

            if(direction=='a')
                newY--;

            if(direction=='d')
                newY++;

            // Wall collision

            if(newX==0 || newX==height-1 ||
               newY==0 || newY==width-1)
                break;

            // Check food

            bool eatingFood=(newX==foodX && newY==foodY);

            // Self collision

            bool collision=false;

            int checkLength=length;

            if(!eatingFood)
                checkLength--;

            for(int i=0; i<checkLength; i++)
            {
                if(newX==snakeX[i] && newY==snakeY[i])
                {
                    collision=true;
                    break;
                }
            }

            if(collision)
                break;

            // Move snake body

            for(int i=length-1; i>0; i--)
            {
                snakeX[i]=snakeX[i-1];
                snakeY[i]=snakeY[i-1];
            }

            X=newX;
            Y=newY;

            snakeX[0]=X;
            snakeY[0]=Y;

            // Eat food

            if(eatingFood)
            {
                score+=10;

                if(length<100)
                {
                    snakeX[length]=snakeX[length-1];
                    snakeY[length]=snakeY[length-1];

                    length++;
                }

                bool onSnake;

                do
                {
                    foodX=1+rand()%(height-2);
                    foodY=1+rand()%(width-2);

                    onSnake=false;

                    for(int i=0; i<length; i++)
                    {
                        if(snakeX[i]==foodX && snakeY[i]==foodY)
                        {
                            onSnake=true;
                            break;
                        }
                    }

                }while(onSnake);
            }

            // Clear inside board

            for(int i=1; i<height-1; i++)
            {
                for(int j=1; j<width-1; j++)
                    board[i][j]=' ';
            }

            board[foodX][foodY]='*';

            // Draw snake

            for(int i=0; i<length; i++)
            {
                if(i==0)
                    board[snakeX[i]][snakeY[i]]='@';
                else
                    board[snakeX[i]][snakeY[i]]='o';
            }

            // Display board

            system("cls");

            for(int i=0; i<height; i++)
            {
                for(int j=0; j<width; j++)
                    cout<<board[i][j];

                cout<<endl;
            }

            cout<<"Score: "<<score;
            cout<<" | Length: "<<length;

            Sleep(150);
        }

        // If Q was pressed, return directly to Main Menu

        if(quitGame)
        {
            playagain=false;
            continue;
        }

        // Game Over

        system("cls");

        cout<<endl;
        cout<<"=================================="<<endl;
        cout<<"           GAME OVER"<<endl;
        cout<<"=================================="<<endl;

        cout<<"Final Score: "<<score<<endl;
        cout<<"Final Length: "<<length<<endl;

        cout<<"Thank you for playing :)"<<endl;

        cout<<"\n1. Play Again"<<endl;
        cout<<"2. Main Menu"<<endl;
        cout<<"3. Exit"<<endl;

        cout<<"Enter your choice: ";
        cin>>option;

        if(option==1)
        {
            playagain=true;
            continue;
        }

        if(option==2)
        {
            playagain=false;
            continue;
        }

        if(option==3)
        {
            cout<<"Thanks for playing!"<<endl;
            return 0;
        }

        cout<<"Invalid choice! Returning to Main Menu."<<endl;

        playagain=false;
        Sleep(1000);
    }

    return 0;
}
