#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>

#define TARGET_FPS 30
#define FRAME_TIME (1000 / TARGET_FPS)  // ~33 ms per frame

void limitFPS(clock_t startTime) {
    clock_t endTime = clock();
    int elapsed = (int)((endTime - startTime) * 1000 / CLOCKS_PER_SEC);
    if (elapsed < FRAME_TIME) {
        Sleep(FRAME_TIME - elapsed);
    }
}
// Add this function below your includes
void gotoxy(int x, int y) {
    COORD coord = {x, y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
void hideCursor() {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

#define ROWS 15
#define COLS 35

// Maze Legend: 1=wall, 0=food, 2=eaten, 3=power pellet
#define ROWS 15 // short height
#define COLS 35   // wide width

int maze[ROWS][COLS] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};


typedef struct {
    int x, y;
    int lives;
    int score;
} Pacman;

typedef struct {
    int x, y; 
} Ghost;

Pacman pac = {1, 1, 3, 0};
Ghost ghost = {10, 5};

void printMaze() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (i == pac.y && j == pac.x)
                printf("P"); // Pac-Man
            else if (i == ghost.y && j == ghost.x)
                printf("G"); // Ghost
            else if (maze[i][j] == 1)
                printf("#"); // Wall
            else if (maze[i][j] == 0)
                printf("."); // Food
            else
                printf(" "); // Empty
        }
        printf("\n");
    }
    printf("\nScore: %d  Lives: %d\n", pac.score, pac.lives);
}

int foodLeft() {
    int count = 0;
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            if (maze[i][j] == 0) count++;
    return count;
}

int main() {
    srand(time(NULL));
     hideCursor();
    char ch;

    while (1) {     
         clock_t StartTime = clock();
        gotoxy(0,0);
        printMaze();

        // Check win condition
        if (foodLeft() == 0) {
            printf("🎉 You Win! Final Score = %d\n", pac.score);
            break;
        }

        // Input for Pac-Man
        if (_kbhit()) {
            ch = _getch();
            if (ch == 72 && maze[pac.y-1][pac.x] != 1) pac.y--;   // up
            else if (ch == 80 && maze[pac.y+1][pac.x] != 1) pac.y++; // down
            else if (ch == 75 && maze[pac.y][pac.x-1] != 1) pac.x--; // left
            else if (ch == 77 && maze[pac.y][pac.x+1] != 1) pac.x++; // right
            else if (ch == 'q') break; // quit
        }

        // Eat food
        if (maze[pac.y][pac.x] == 0) {
            maze[pac.y][pac.x] = 2;
            pac.score += 10;
        }

        // Ghost random movement
        int dir = rand() % 4;
        if (dir == 0 && maze[ghost.y-1][ghost.x] != 1) ghost.y--;
        else if (dir == 1 && maze[ghost.y+1][ghost.x] != 1) ghost.y++;
        else if (dir == 2 && maze[ghost.y][ghost.x-1] != 1) ghost.x--;
        else if (dir == 3 && maze[ghost.y][ghost.x+1] != 1) ghost.x++;

        // Collision with ghost
        if (pac.x == ghost.x && pac.y == ghost.y) {
            pac.lives--;
            pac.x = 1; pac.y = 1; // reset position
            if (pac.lives == 0) {
                gotoxy(0,0);
                printMaze();
                printf("💀 Game Over! Final Score = %d\n", pac.score);
                break;
            }
        }

          limitFPS(StartTime);
    }

    return 0;
}
