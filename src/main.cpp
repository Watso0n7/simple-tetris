#include <bits/stdc++.h>
#include <conio.h>
#define vvc vector<vector<char>>
using namespace std;

char grid[21][11];
int score = 0;


vvc T_Block = { // 3x3
    {'.', '#', '.'},
    {'#', '#', '#'},
    {'.', '.', '.'}
};

vvc L_Block = { // 3x3
    {'.', '#', '.'},
    {'.', '#', '.'},
    {'.', '#', '#'}
};

vvc O_Block = { // 2x2
    {'#', '#'},
    {'#', '#'}
};

vvc S_Block = { // 3x3
    {'.', '#', '#'},
    {'#', '#', '.'},
    {'.', '.', '.'}
};

vvc I_Block = { // 4x4
    {'.', '.', '.', '.'},
    {'#', '#', '#', '#'},
    {'.', '.', '.', '.'},
    {'.', '.', '.', '.'}
};

vector<vvc> allBlocks = {
    T_Block, L_Block, O_Block, S_Block, I_Block
};

void rotate(){
    return ;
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

    int blockNum = (int) distribution(generator);
    int x = allBlocks[blockNum].size();
    int y = allBlocks[blockNum][0].size();

    int placefromx = 1, placefromy = 4;

    for(int i = 0; i < x; i++){
        for(int j = 0; j < y; j++){
            grid[placefromx + i][placefromy + j] = allBlocks[blockNum][i][j];
        }
    }
}

void update(){
    return ;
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

    while(true){
        cout << "\033[H";

        for(int x = 0; x < 21; x++){
            for(int y = 0; y < 11; y++){
                cout << grid[x][y];
            }
            cout << "\n";
        }
        cout << scoreStr << score << "\n";
        cout << status << "\n";

        // input keyboard
        if(_kbhit()){
            char ch = _getch();
            if(ch == 'q') break;
            status = string("pressed : ") + ch;
        }
        this_thread::sleep_for(chrono::milliseconds(30));
    }
    cout << "\033[?25h";
    return 0;
}