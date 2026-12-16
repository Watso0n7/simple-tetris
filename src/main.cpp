#include <bits/stdc++.h>
#include <conio.h>
#define vvc vector<vector<char>>
using namespace std;

char grid[21][11];
int score = 0;
int blockNum;
bool isSettling = false;

vvc curBlock;
int curX = 0, curY = 4;

vvc T_Block = { // 3x3
    {'.', 'T', '.'},
    {'T', 'T', 'T'},
    {'.', '.', '.'}
};

vvc L_Block = { // 3x3
    {'.', 'L', '.'},
    {'.', 'L', '.'},
    {'.', 'L', 'L'}
};

vvc O_Block = { // 2x2
    {'O', 'O'},
    {'O', 'O'}
};

vvc S_Block = { // 3x3
    {'.', 'S', 'S'},
    {'S', 'S', '.'},
    {'.', '.', '.'}
};

vvc I_Block = { // 4x4
    {'.', '.', '.', '.'},
    {'I', 'I', 'I', 'I'},
    {'.', '.', '.', '.'},
    {'.', '.', '.', '.'}
};

vector<vvc> allBlocks = {
    T_Block, L_Block, O_Block, S_Block, I_Block
};

bool validMove(int nextX, int nextY){
    int sz = curBlock.size();

    for(int i = 0; i < sz; i++){
        for(int j = 0; j < sz; j++){
            if(curBlock[i][j] == '.') continue;

            int boardX = nextX + i;
            int boardY = nextY + j;

            if(boardX < 0 || boardX >= 21 || boardY < 0 || boardY >= 11) return false;
            if(grid[boardX][boardY] != '.') return false;
        }
    }
    return true;
}

void drawnblock(){
    mt19937 generator(random_device{}());
    uniform_int_distribution<size_t> distribution(0, 4);

    /*
        0 = T Block
        1 = L --//--
        2 = 0 --//--
        3 = S --//--
        4 = I --//-- 
    */

    blockNum = (int) distribution(generator);
    curBlock = allBlocks[blockNum];
    curX = 0; curY = 4;
}

void rotate(){
    vvc prev = curBlock;
    int sz = curBlock.size();

    for(int i = 0; i < sz; i++){
        for(int j = i + 1; j < sz; j++){
            swap(curBlock[i][j], curBlock[j][i]);
        }
    }

    for(int i = 0; i < sz; i++){
        for(int j = 0; j < sz / 2; j++){
            swap(curBlock[i][j], curBlock[i][sz - j - 1]);
        }
    }

    if(!validMove(curX, curY)){
        curBlock = prev;
    }
}

void lockBlock(){
    int sz = curBlock.size();
    for(int i = 0; i < sz; i++){
        for(int j = 0; j < sz; j++){
            if(curBlock[i][j] != '.'){
                grid[curX + i][curY + j] = curBlock[i][j];
            }
        }
    }
}

bool clearedlines(){
    bool clear = false;
    int linescleared = 0;

    for(int i = 20; i >= 0; i--){
        bool full = true;
        for(int j = 0; j < 11; j++){
            if(grid[i][j] == '.'){
                full = false;
                break;
            }
        }

        if(full){
            for(int j = 0; j < 11; j++){
                grid[i][j] = '.';
            }
            linescleared++;
            clear = true;
        }
    }
    score += linescleared * 100;
    return clear;
}

bool stepGravity(){
    bool movedAny = false;

    for(int r = 20; r >= 0; r--){
        for(int c = 0; c < 11; c++){
            if(grid[r][c] != '.' && grid[r + 1][c] == '.'){
                grid[r + 1][c] = grid[r][c];
                grid[r][c] = '.';
                movedAny = true;
            }
        }
    }

    return movedAny;
}

void update(){
    char grid2[21][11];

    for(int i = 0; i < 21; i++){
        for(int j = 0; j < 11; j++){
            grid2[i][j] = grid[i][j];
        }
    }

    if(!isSettling){
        int sz = curBlock.size();
        for(int i = 0; i < sz; i++){
            for(int j = 0; j < sz; j++){
                if(curBlock[i][j] != '.'){
                    grid2[curX + i][curY + j] = curBlock[i][j];
                }
            }
        }
    }

    for(int i = 0; i < 21; i++){
        for(int j = 0; j < 11; j++){
            cout << grid2[i][j];
        }
        cout << endl;
    }
}

signed main(){
    cout << "\033[?25l\033[2J"; // ANSI CODE

    for(int x = 0; x < 21; x++){
        for(int y = 0; y < 11; y++){
            grid[x][y] = '.';
        }
    }

    string scoreStr = "Score : ";
    string status = "pressed : -";

    drawnblock();
    int droptimer = 0;
    int settleTimer = 0;

    while(true){
        cout << "\033[H";

        update();

        cout << scoreStr << score << "\n";
        cout << status << "\n";

        // input keyboard
        if(_kbhit()){
            char ch = _getch();
            if(ch == 'q') break;
            if(ch == 'a' && validMove(curX, curY - 1)) curY--;
            if(ch == 'd' && validMove(curX, curY + 1)) curY++;
            if(ch == 's' && validMove(curX + 1, curY)) curX++; 
            if(ch == 'r') rotate();
            status = string("pressed : ") + ch;
        }

        if(!isSettling){
            droptimer++;
            if(droptimer >= 15){
                droptimer = 0;
                if(validMove(curX + 1, curY)){
                    curX++;
                } else {
                    lockBlock();
                    if(clearedlines()){
                        isSettling = true;
                        settleTimer = 0;
                    } else {
                        drawnblock();
                    }
                }
            }
        } else {
            settleTimer++;
            if(settleTimer >= 5){
                settleTimer = 0;
                if(!stepGravity()){
                    if(!clearedlines()){
                        isSettling = false;
                        drawnblock();
                    }
                }
            }
        }

        this_thread::sleep_for(chrono::milliseconds(30));
    }
    cout << "\033[?25h";
    return 0;
}