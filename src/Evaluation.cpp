#include "Evaluation.h"

int Evaluation::evaluate(Board& board) {
    int score = 0;
    int values[128] = {};
    values['p'] = 100;
    values['n'] = 320;
    values['b'] = 330;
    values['r'] = 500;
    values['q'] = 900;
    values['k'] = 20000;
    for(int r=0; r<8; r++) {
        for(int c=0; c<8; c++) {
            Piece p = board.board[r][c];
            if(p.type == '.') continue;
            int val = values[(int)p.type];
            score += p.white ? val : -val;
        }
    }
    return score;
}