#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include <cstdlib>
using namespace std;

const int ROWS = 15;
const int COLS = 30;
const int MAX_SNAKE = 500;
const int DIR_UP = 0, DIR_DOWN = 1, DIR_LEFT = 2, DIR_RIGHT = 3;
const int STATE_MENU = 0, STATE_PLAYING = 1, STATE_GAME_OVER = 2;

struct Point {
    int row;
    int col;
};

char board[ROWS][COLS];

Point snake[MAX_SNAKE];
int tailIdx = 0;
int headIdx = 2;
int length = 3;

int currentDir = DIR_RIGHT;
int nextDir = DIR_RIGHT;

Point food;
int score = 0;
int tickDelay = 110;
int gameState = STATE_MENU;

int main()
{
    cout << "Hello World";
}

