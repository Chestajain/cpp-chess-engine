#include "AI.h"
#include "Evaluation.h"
#include "Constants.h"
#include <algorithm>
#include <iostream>
#include<vector>

using namespace std;

int AI::minimax(Board& board, int depth, int alpha, int beta, bool maximizingPlayer){
    if(board.isCheckmate()) {
        if(maximizingPlayer)
            return -MATE_SCORE;
        else
            return MATE_SCORE;
    }
    if(board.isStalemate()) {
        return 0;
    }
    if(depth == 0) {
        return Evaluation::evaluate(board);
    }

    vector<Move> moves = board.generateLegalMoves();

    if(moves.empty()) {
        return Evaluation::evaluate(board);
    }
    if(maximizingPlayer) {
        int bestScore = -INF;
        for (const auto& move : moves) {
            board.makeMove(move);
            int score = minimax(board, depth - 1, alpha, beta, false);
            board.undoMove();
            bestScore = max(bestScore, score);
            alpha = max(alpha, bestScore);
            if (beta <= alpha) break;
        }
        return bestScore;
    }
    else{
        int bestScore = INF;
        for (const auto& move : moves) {
            board.makeMove(move);
            int score = minimax(board, depth - 1, alpha, beta, true);
            board.undoMove();
            bestScore = std::min(bestScore, score);
            beta = std::min(beta, bestScore);
            if (beta <= alpha) break;
        }
        return bestScore;
    }
}

Move AI::findBestMove(Board& board, int depth) {
    vector<Move> legalMoves = board.generateLegalMoves();
    Move bestMove = legalMoves[0];
    bool maximizingPlayer = board.whiteToMove;
    int bestScore = maximizingPlayer ? -INF : INF;

    cout << "Evaluating "<< legalMoves.size()<< " moves...\n";

    for (const auto& move : legalMoves) {
        board.makeMove(move);
        int score = minimax( board, depth-1, -INF, INF, !maximizingPlayer);
        board.undoMove();
        cout << "Move "<< move.toString()<< " -> score "<< score<< "\n";
        if (maximizingPlayer) {
            if (score > bestScore) {
                bestScore = score;
                bestMove = move;
            }
        }
        else {
            if (score < bestScore) {
                bestScore = score;
                bestMove = move;
            }
        }
    }

    cout << "Best evaluation: "<< bestScore<< "\n";
    return bestMove;
}