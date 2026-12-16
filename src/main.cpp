#include <bits/stdc++.h>
#include <conio.h>
using namespace std;

char grid[21][11];

signed main(){
    cout << "\033[?25l\033[2J"; // ANSI CODE

    for(int x = 0; x < 21; x++){
        for(int y = 0; y < 11; y++){
            grid[x][y] = '.';
        }
    }

    string status = "pressed : -";

    while(true){
        cout << "\033[H";

        for(int x = 0; x < 21; x++){
            for(int y = 0; y < 11; y++){
                cout << grid[x][y];
            }
            cout << "   \n";
        }
        cout << status << "  \n";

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