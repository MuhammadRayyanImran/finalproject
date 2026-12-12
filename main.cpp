#include<iostream>
#include<conio.h>
#include<windows.h>
#include<cstdlib>
#include<ctime>
using namespace std;
int main()
{

    const int height=17;
    const int width=34;
    char board[height][width];
    for (int i=0;i<height;i++)
    {
        for (int j=0;j<width;j++)
        {
            if (i==0 || i==height-1 || j==0 || j==width-1)
            board[i][j]='#';
            else
                board[i][j]=' ';
        }
    }
    srand(time(0));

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
   
    
    while (true)
    {
       if (_kbhit())
    {
    char key = _getch();

    if (key=='w' && direction!='s')
        direction='w';

    if (key=='s' && direction!='w')
        direction='s';

    if (key=='a' && direction!='d')
        direction='a';

    if (key=='d' && direction!='a')
        direction='d';
}

        system("cls");
            if (direction=='w')
            {
                X--;
            }
            if (direction=='s')
            {
                X++;
            }
            if (direction=='a')
            {
                Y--;
            }
            if (direction=='d')
            {
                Y++;
            }
        
        if (X == 0 || X == height-1 || Y == 0 || Y == width-1)
        {
            break;
        }
        
        for(int i=1; i<height-1; i++)
{
    for(int j=1; j<width-1; j++)
    {
        board[i][j]=' ';
    }
}
        if(X==foodX && Y==foodY)
        {
score+=10;
            if(length < 100)
        {
        snakeX[length] = snakeX[length-1];
        snakeY[length] = snakeY[length-1];
        length++;
        }
    bool onSnake;
do{
            foodX=2+rand() % (height-2);
            foodY=2+rand() % (width-2);
             onSnake = false;
            for(int i=0; i<length; i++)
            {
                if(snakeX[i]==foodX && snakeY[i]==foodY)
                {
                    onSnake = true;
                    break;
                }
            }
        }
        while(onSnake);
        }
for(int i=length-1;i>0;i--)
{
snakeX[i]=snakeX[i-1];
snakeY[i]=snakeY[i-1];
}

// Update head position
snakeX[0]=X;
snakeY[0]=Y;

//self collision
bool collision = false;
for (int i=1;i<length;i++) {
    if (X == snakeX[i] && Y == snakeY[i]) {
        collision = true;
        break;
    }
}
if (collision) {
    break;
}

board[foodX][foodY]='*';

// Draw snake
for (int i=0; i<length; i++)
{
    if (i==0)
        board[snakeX[i]][snakeY[i]]='@';
    else
        board[snakeX[i]][snakeY[i]]='o';
}
        
        for (int i=0;i<height;i++)
        {
            for (int j=0;j<width;j++)
            {
                cout<<board[i][j];
            }
            
            cout<<endl;
        }

        // Display score and length
        cout << "Score: " << score;
        cout << " | Length: " << length;
        Sleep(150);
        }

    //Game Over Message
    cout<<endl;
    cout<<"=================================="<<endl;
    cout<<" Bohat ho Gaya Tera. Game Over!"<<endl;
    cout<<"=================================="<<endl;
    cout<<"Final Score: "<<score<<endl;
    cout<<"Final Lenghth: "<<length<<endl;
    cout<<"Tuwada Thank you for playing :)"<<endl;

}
