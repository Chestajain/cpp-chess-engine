#include <emscripten/bind.h>
#include "Board.h"
#include "AI.h"
#include <string>

// Keep this if you like, but we will be explicit below
using namespace emscripten;

std::string getBestMoveFromFen(std::string fen, int depth) {
    Board board;
    board.loadFromFen(fen);
    
    AI ai;
    Move bestMove = ai.findBestMove(board, depth);
    
    return bestMove.toString();
}

// FIX: Use emscripten::function to tell the compiler exactly which one to use
EMSCRIPTEN_BINDINGS(engine_module) {
    emscripten::function("getBestMoveFromFen", &getBestMoveFromFen);
}