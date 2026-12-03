#include <iostream>
using namespace std;

int main() {
    const int height = 17; 
    const int width = 32; 
    char grid[height][width];

    int score = 0;
    int length = 3;
    int speed = 1;
  const int Max_L=450;
     int snakeX[Max_L];
     int snakeY[Max_L];
     int tail=0;
    int head=2;

    snakeX[0] = 8;
    snakeY[0] = 8;
    snakeX[1] = 9;
    snakeY[1] = 8;
    snakeX[2] = 10;
    snakeY[2] = 8;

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
    int nextX=snakeX[head];
    int nextY=snakeY[head];
    char dir='R';
    if(dir=='R'){
        nextX++;
    }
    else if(dir=='L'){
        nextX--;
    }
    else if(dir=='U'){
        nextY--;
    }
    else if(dir=='D'){
        nextY++;
    }
    head=(head+1)%Max_L;
    snakeX[head]=nextX;
    snakeY[head]=nextY;
    tail=(tail+1)%Max_L;

    int idx=tail;
    while(true){
        if(idx==head){
        grid[snakeY[idx]][snakeX[idx]]='@';
    break;}
    
    else{
        grid[snakeY[idx]][snakeX[idx]]='o';
    }
    idx=(idx+1)%Max_L;
    }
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


