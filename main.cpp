#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include <cstdlib>
#include <fstream>
#include <string>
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
char levelMap[ROWS][COLS];
int currentLevel = 1;
int startRow = 7;
int startCol = 15;

Point snake[MAX_SNAKE];
int tailIdx = 0;
int headIdx = 2;
int length = 3;

int currentDir = DIR_RIGHT;
int nextDir = DIR_RIGHT;

Point food;
int score = 0;
int Delay = 110;
int gameState = STATE_MENU;

Point specialFood;
bool specialActive = false; // state of the special food
int specialTimer = 0; // Time it takes for the food to appear
int foodEaten = 0; // count eaten food

void Board();
void drawFrame();
void Snake();
void spawnFood();
void handleInput();
void moveSnake();
void spawnSpecialFood();
bool loadLevel(string filename);

int main() {
    srand(time(0));

    int highScore = 0;

    ifstream inFile;
    inFile.open("highScore.txt");
    inFile >> highScore;
    inFile.close();

    int choice;
    bool running = true;
    gameState = STATE_MENU;

    while (running == true) {
        if (gameState == STATE_MENU) {
            system("cls");

            cout << "===============================" << endl;
            cout << "           SNAKE GAME          " << endl;
            cout << "===============================" << endl;
            cout << "   High Score: " << highScore << endl;
            cout << endl;
            cout << "Controls: W/A/S/D | P: Pause"  << endl;
            cout << "Goal: Eat '*' to grow | '$' (+50)"  << endl;
            cout << endl;
            cout << "1. Start Game" << endl;
            cout << "2. Quit" << endl;
            cout << endl;

            do {
                cout << "Choose an Option: ";
                cin >> choice;

                if (cin.fail()) {
                    cin.clear();
                    choice = 0;
                }
                cin.ignore(1000, '\n');

                switch (choice) {
                    case 1: {
                        currentLevel = 1;
                        score = 0;
                        foodEaten = 0;
                        Delay = 110;

                        if (!loadLevel("level1.txt")) {
                            Board();
                        }

                        Snake();
                        spawnFood();
                        system("cls");
                        gameState = STATE_PLAYING;
                        break;
                    }

                    case 2: {
                        cout << "===== EXITING =====" << endl;
                        running = false;
                        break;
                    }

                    default: {
                        cout << "Invalid Choice! Please try again" << endl;
                    }
                }
            } while (choice != 1 && choice != 2);

        } else if (gameState == STATE_PLAYING) {
            while (gameState == STATE_PLAYING) {
                handleInput();
                moveSnake();

                if (gameState == STATE_PLAYING) {
                    drawFrame();
                    Sleep(Delay);
                }
            }
        } else if (gameState == STATE_GAME_OVER) {
            system("cls");

            cout << "===============================" << endl;
            cout << "           GAME OVER          " << endl;
            cout << "===============================" << endl;
            cout << endl;
            cout << "===== GAME OVER =====" << endl;
            cout << "Final Score: " << score << " | Final Length: " << length << endl;

            if (score > highScore) {
                highScore = score;
                ofstream outFile;
                outFile.open("highScore.txt");
                outFile << highScore;
                outFile.close();
                cout << "NEW HIGH SCORE" << endl;
            }

            cout << "--------------------------------------------------" << endl;
            cout << endl;
            cout << "1. Start Game" << endl;
            cout << "2. Main Menu" << endl;
            cout << "3. Quit" << endl;
            cout << endl;

            do {
                cout << "Choose an Option: ";
                cin >> choice;

                if (cin.fail()) {
                    cin.clear();
                    choice = 0;
                }
                cin.ignore(1000, '\n');

                switch (choice) {
                    case 1: {
                        currentLevel = 1;
                        score = 0;
                        foodEaten = 0;
                        Delay = 110;

                        if (!loadLevel("level1.txt")) {
                            Board();
                        }

                        Snake();
                        spawnFood();
                        system("cls");
                        gameState = STATE_PLAYING;
                        break;
                    }

                    case 2: {
                        gameState = STATE_MENU;
                        break;
                    }

                    case 3: {
                        cout << "===== EXITING =====" << endl;
                        running = false;
                        break;
                    }

                    default: {
                        cout << "Invalid Choice! Please try again" << endl;
                    }
                }
            } while (choice < 1 || choice > 3);
        }
    }
}

void Board() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (r == 0 || r == ROWS - 1 || c == 0 || c == COLS - 1) {
                levelMap[r][c] = '#';
            } else {
                levelMap[r][c] = ' ';
            }
        }
    }

    //Default starting position
    startRow = 7;
    startCol = 15;
}

void drawFrame() {
    COORD cursorPos = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cursorPos);

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            board[r][c] = levelMap[r][c];
        }
    }

    board[food.row][food.col] = '*';

    if (specialActive == true) {
        board[specialFood.row][specialFood.col] = '$';
    }

    for (int i = 0; i < length; i++) {
        int idx = (tailIdx + i) % MAX_SNAKE;
        board[snake[idx].row][snake[idx].col] = 'o';
    }

    board[snake[headIdx].row][snake[headIdx].col] = 'O';

    cout << "Lvl: " << currentLevel << " | Score: " << score << " | Length: " << length << " | Speed: " << (1000 / Delay) << " move/s";

    if (specialActive == true) {
        cout << " | Bonus ($): " << specialTimer << "   ";
    } else {
        cout << "                  ";
    }
    cout << endl << endl;

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            cout << board[r][c];
        }

        cout << endl;
    }
}

void Snake() {
    tailIdx = 0;
    headIdx = 2;
    length = 3;
    currentDir = DIR_RIGHT;
    nextDir = DIR_RIGHT;
    specialActive = false;
    specialTimer = 0;

    snake[0].row = startRow;
    snake[0].col = startCol - 2;
    snake[1].row = startRow;
    snake[1].col = startCol - 1;
    snake[2].row = startRow;
    snake[2].col = startCol;
}

void spawnFood() {
    bool validSpot = false;
    int r, c;

    while (!validSpot) {
        r = rand() % (ROWS - 2) + 1;
        c = rand() % (COLS - 2) + 1;
        validSpot = true;

        // Reject if this spot has a wall or obstacle
        if (levelMap[r][c] != ' ') {
            validSpot = false;
            continue;
        }

        for (int i = 0; i < length; i++) {
            int idx = (tailIdx + i) % MAX_SNAKE;

            if (snake[idx].row == r && snake[idx].col == c) {
                validSpot = false;
                break;
            }
        }
    }

    food.row = r;
    food.col = c;
}
void handleInput() {
    if (kbhit()) {
        char key = getch();

        // Pausing mechanism
        if (key == 'p' || key == 'P') {
            COORD pausePos = {0, 1};
            SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pausePos);
            cout << "[PAUSED - Press P to resume]";

            //Resuming mechanism
            while (true) {
                char resumeKey = getch();
                if (resumeKey == 'p' || resumeKey == 'P') {
                    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pausePos);
                    cout << "                            ";
                    break;
                }
            }
        }

        if (key == 'w' || key == 'W') {
            if (currentDir != DIR_DOWN) {
                nextDir = DIR_UP;
            }
        }
        else if (key == 's' || key == 'S') {
            if (currentDir != DIR_UP) {
                nextDir = DIR_DOWN;
            }
        }
        else if (key == 'a' || key == 'A') {
            if (currentDir != DIR_RIGHT) {
                nextDir = DIR_LEFT;
            }
        }
        else if (key == 'd' || key == 'D') {
            if (currentDir != DIR_LEFT) {
                nextDir = DIR_RIGHT;
            }
        }
    }
}
void moveSnake() {
    currentDir = nextDir;

    Point newHead = snake[headIdx];

    if (currentDir == DIR_UP) {
        newHead.row--;
    }
    else if (currentDir == DIR_DOWN) {
        newHead.row++;
    }
    else if (currentDir == DIR_LEFT) {
        newHead.col--;
    }
    else if (currentDir == DIR_RIGHT) {
        newHead.col++;
    }

    if (newHead.row <= 0 || newHead.row >= ROWS - 1 || newHead.col <= 0 || newHead.col >= COLS - 1 || levelMap[newHead.row][newHead.col] == '#') {
        gameState = STATE_GAME_OVER;
        return;
    }

    // Col and Rows of the head and food should be equal
    bool ateRegular = (newHead.row == food.row && newHead.col == food.col);
    bool ateSpecial = (specialActive && newHead.row == specialFood.row && newHead.col == specialFood.col);

    int startCheck = 1;
    if (ateRegular == true || ateSpecial == true) {
        startCheck = 0;
    }

    for (int i = startCheck; i < length; i++) {
        int idx = (tailIdx + i) % MAX_SNAKE;
        if (snake[idx].row == newHead.row && snake[idx].col == newHead.col) {
            gameState = STATE_GAME_OVER;
            return;
        }
    }

    headIdx = (headIdx + 1) % MAX_SNAKE;
    snake[headIdx] = newHead;

    if (ateRegular) {
        score += 10;
        length++;
        foodEaten++;
        spawnFood();

        //Speed increase
        if (foodEaten % 5 == 0 && Delay > 40) {
            Delay -= 15;
        }

        //Swapping special food
        if (foodEaten % 4 == 0 && !specialActive) {
            spawnSpecialFood();
        }
    } else if (ateSpecial == true) {
        score += 50;
        length++;
        specialActive = false;
        specialTimer = 0;

    } else {
        tailIdx = (tailIdx + 1) % MAX_SNAKE;
    }

    if (specialActive == true) {
        specialTimer--;
        if (specialTimer <= 0) {
            specialActive = false;
        }
    }

    //Progress Levels when hitting every 100 points
    if (currentLevel < 3 && score >= currentLevel * 100) {
        currentLevel++;

        string nextFile;

        nextFile = "level" + to_string(currentLevel) + ".txt";

        if (!loadLevel(nextFile)) {
            Board();
        }

        Snake();
        spawnFood();
        system("cls");
    }
}

void spawnSpecialFood() {
    bool validSpot = false;
    int r, c;

    while (!validSpot) {
        r = rand() % (ROWS - 2) + 1;
        c = rand() % (COLS - 2) + 1;
        validSpot = true;

        // Check that it not spawns on a wall or obstacle
        if (levelMap[r][c] != ' ') {
            validSpot = false;
            continue;
        }

        // Check that it not spawns on regular food
        if (r == food.row && c == food.col) {
            validSpot = false;
        }

        // Check that it not spawns on the snake body
        for (int i = 0; i < length; i++) {
            int idx = (tailIdx + i) % MAX_SNAKE;

            if (snake[idx].row == r && snake[idx].col == c) {
                validSpot = false;
                break;
            }
        }
    }

    specialFood.row = r;
    specialFood.col = c;
    specialActive = true;
    specialTimer = 30;
}

bool loadLevel(string filename) {
    ifstream file;
    file.open(filename);

    if (!file.is_open()) {
        return false;
    }

    string line;
    int rowCount = 0; //Correct num of rows
    int startCount = 0; //Checks if O (starting position) is present
    int freeCells = 0; //counts the number of free spaces in grid

    while (getline(file, line)) {

        // Validation for the Grid Size
        if (line.length() != COLS || rowCount >= ROWS) {
            file.close();
            return false;
        }

        for (int c = 0; c < COLS; c++) {
            char ch = line[c];

            if (ch == '#') {
                levelMap[rowCount][c] = '#';
            } else if (ch == ' ') {
                levelMap[rowCount][c] = ' ';
                freeCells++;
            } else if (ch == 'O') {
                levelMap[rowCount][c] = ' ';
                startRow = rowCount;
                startCol = c;
                startCount++;
                freeCells++;
            } else {
                file.close();
                return false;
            }
        }

        rowCount++;
    }

    file.close();

    // Validation to see the level is playable
    if (rowCount != ROWS || startCount != 1 || freeCells < 20) {
        return false;
    }

    return true;
}