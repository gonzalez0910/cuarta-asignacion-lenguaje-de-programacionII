#include <iostream>
#include <vector>
#include <string>
#include <conio.h> 
#include <windows.h> 
using namespace std;

struct Cell { int x, y; };

HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

void setCursorPos(int x, int y) {
    COORD c; 
    c.X = (SHORT)x;
    c.Y = (SHORT)y;
    SetConsoleCursorPosition(hOut, c);
}

void clearScreen() {
    system("cls");
}

void drawMaze(const vector<string>& maze) {
    setCursorPos(0, 0);
    for (size_t i = 0; i < maze.size(); ++i) {
        cout << maze[i] << "\n";
    }
}

bool inBounds(const vector<string>& maze, int nx, int ny) {
    if (ny < 0 || ny >= (int)maze.size()) return false;
    if (nx < 0 || nx >= (int)maze[0].size()) return false;
    return true;
}

bool isWalkable(const vector<string>& maze, int nx, int ny) {
    if (!inBounds(maze, nx, ny)) return false;
    char ch = maze[ny][nx];
    return ch == ' ' || ch == 'P' || ch == 'G';
}

int main() {
    
    vector<string> maze;
    maze.push_back("####################");
    maze.push_back("#P      #         #");
    maze.push_back("# ###### # ######  #");
    maze.push_back("#      # #      #  #");
    maze.push_back("###### # ###### #  #");
    maze.push_back("#      #        #  #");
    maze.push_back("# ###### ###### #  #");
    maze.push_back("#        #      #  #");
    maze.push_back("##################G#");

    int rows = (int)maze.size();
    int cols = (int)maze[0].size();

  
    Cell player; player.x = 1; player.y = 1;
    Cell ghost;  ghost.x = cols - 2; ghost.y = rows - 1;

  
    maze[player.y][player.x] = 'P';
    maze[ghost.y][ghost.x]   = 'G';

    
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hOut, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &cursorInfo);

    clearScreen();
    drawMaze(maze);

    bool running = true;
    while (running) {
      
        int dx = 0, dy = 0;
        if (_kbhit()) {
            int ch = _getch();
            if (ch == 'q' || ch == 'Q') {
                running = false;
            } else if (ch == 0 || ch == 224) {
                int k = _getch();
                if (k == 72) dy = -1; 
                else if (k == 80) dy = +1;
                else if (k == 75) dx = -1; 
                else if (k == 77) dx = +1;
            }
        }

        
        if (dx != 0 || dy != 0) {
            int nx = player.x + dx;
            int ny = player.y + dy;
            if (inBounds(maze, nx, ny)) {
                if (maze[ny][nx] == '#') {
                    clearScreen();
                    cout << "You Lose!\n";
                    break;
                } else {
                    maze[player.y][player.x] = ' ';
                    player.x = nx; player.y = ny;
                    maze[player.y][player.x] = 'P';
                }
            }
        }

       
        maze[ghost.y][ghost.x] = ' ';
        if (ghost.x < player.x && isWalkable(maze, ghost.x + 1, ghost.y)) ghost.x++;
        else if (ghost.x > player.x && isWalkable(maze, ghost.x - 1, ghost.y)) ghost.x--;
        if (ghost.y < player.y && isWalkable(maze, ghost.x, ghost.y + 1)) ghost.y++;
        else if (ghost.y > player.y && isWalkable(maze, ghost.x, ghost.y - 1)) ghost.y--;
        maze[ghost.y][ghost.x] = 'G';

       
        if (ghost.x == player.x && ghost.y == player.y) {
            clearScreen();
            cout << "You Lose!\n";
            break;
        }

      
        if (player.x == cols - 2 && player.y == rows - 2) {
            clearScreen();
            cout << "You Win!\n";
            break;
        }

     
        clearScreen();
        drawMaze(maze);

        Sleep(80);
    }

  
    GetConsoleCursorInfo(hOut, &cursorInfo);
    cursorInfo.bVisible = TRUE;
    SetConsoleCursorInfo(hOut, &cursorInfo);

    return 0;
}

