#pragma once
#include <vector>
#include <stack>
#include <string>
#include "Move.h"

using namespace std;


struct Piece {
    char type;
    bool white;
    Piece(char t='.', bool w=true) : type(t), white(w) {}
};

struct UndoState {
    Move move;
    Piece captured;
    bool whiteToMove;
    bool whiteCastleKing;
    bool whiteCastleQueen;
    bool blackCastleKing;
    bool blackCastleQueen;
    int epRow;
    int epCol;
};

class Board {
    public:
    void loadFromFen(const std::string& fen);
    Piece board[8][8];
    bool whiteToMove = true;
    bool whiteCastleKing = true;
    bool whiteCastleQueen = true;
    bool blackCastleKing = true;
    bool blackCastleQueen = true;
    int epRow = -1;
    int epCol = -1;
    stack<UndoState> history;

    Board();
    void reset();
    void print() const;
    bool inBounds(int r, int c) const;
    vector<Move> generatePseudoMoves();
    vector<Move> generateLegalMoves();
    void generatePawnMoves(vector<Move>& moves, int r, int c);
    void generateKnightMoves(vector<Move>& moves, int r,int c);
    void generateSlidingMoves(vector<Move>& moves, int r,int c,const vector<pair<int,int>>& dirs);
    void generateKingMoves(vector<Move>& moves, int r,int c);
    bool makeMove(const Move& move);
    void undoMove();
    bool isSquareAttacked(int row,int col,bool byWhite);
    bool inCheck(bool white);
    bool isCheckmate();
    bool isStalemate();
};