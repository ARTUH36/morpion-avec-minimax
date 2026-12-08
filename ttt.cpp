#include <iostream>
#include <vector>
#include <algorithm>
#include <math.h>
#include <chrono> 
#include <thread>
#include <windows.h>
using namespace std;
int gamestate = 1;
vector<int> matrix = {
    0, 0, 0,
    0, 0, 0,
    0, 0, 0
};
vector<vector<int>> wins = {
    {0, 1, 2},
    {3, 4, 5},
    {6, 7, 8},
    {0, 3, 6},
    {1, 4, 7},
    {2, 5, 8},
    {0, 4, 8},
    {2, 4, 6}
};
void _sleep_(int milliseconds) {
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}
bool draw() {
    for (int i : matrix) {
        if (i == 0) {
            return true;
        }
    }
    return false;
}
int winner() {
    for (vector<int> i : wins) {
        int a = i[0];
        int b = i[1];
        int c = i[2];

        if (((matrix[a] == matrix[b]) && (matrix[b] == matrix[c])) && matrix[a] != 0) {
            return matrix[a];
        } 
    }
    if (draw() == false) {
            return 4;
        }
    return 0;
}

void render() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    SetConsoleCursorPosition(hOut, {0, 0});
    int iter_count = 0;
    for (int i : matrix) {
        iter_count++;
        std::cout << i << " ";
        if (iter_count % 3 == 0) {
            std::cout << "\n";
        }
    }
    // HANDLE hOut2 = GetStdHandle(STD_OUTPUT_HANDLE);
    // SetConsoleCursorPosition(hOut2, {0, 5});

    // for (int i : p) { 
    //     std::cout << i << " ";
    // }
        
    
}
int minimax(bool player, int depth) {
    
    vector<int> list = {};
   
    int point = 0;
    int max = -100;
    int min = 100;
    if (player) {
        point = 1;
    } else {point = 2;}
    int win = winner();
    if (win == 2) {
        return -10 + depth;
    } else if (win == 1) {
        return 10 - depth;
    } else if (win == 4) {
        return 0;
    }
        for (int x = 0; x < 9; x++) {
            if (matrix[x] == 0) {
            matrix[x] = point;
            int result = minimax(!player, depth++);
            list.push_back(result);
            matrix[x] = 0;
            }
        }
        if (player) {
            for (int i : list) {
                if (i > max) {
                    max = i;
                }
            }
            return max;
        }
        if (!player) {
            for (int i : list) {
                if (i < min) {
                    min = i;
                }
            }
            return min;
        }

        
    
}
int move() {
    int max = -100;
    int index = -1;
    int cc = -1;
    vector<int> scores = {
            
        };

    for (int i = 0; i < 9; i++) {
        if (matrix[i] == 0) {
        int score = 0;
        matrix[i] = 1;
        score = minimax(false, 0);
        scores.push_back(score);
        matrix[i] = 0;
        } else {
            scores.push_back(-1000);
        }

    }
    for (int i : scores) {
        cc++;
        if (i > max) {
            max = i;
            index = cc;
        }
    }
    return index;
}

void game() {
        int input;
        std::cin >> input;
        matrix[input] = 2;
        int bot_input = move();
        matrix[bot_input] = 1; 
        render();
        if (winner() == 0) {
        game();
        }
}

int main() {
    int bot_input = move();
    matrix[bot_input] = 1;
    render();
    game();
    return 0;
}