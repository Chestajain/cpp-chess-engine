#pragma once
#include "Board.h"

class AI {
public:
    int minimax(Board& board, int depth, int alpha, int beta, bool maximizing);
    Move findBestMove(Board& board, int depth);
};