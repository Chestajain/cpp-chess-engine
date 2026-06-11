#pragma once
#include <string>

using namespace std;

struct Move {
    int fromRow;
    int fromCol;
    int toRow;
    int toCol;
    char promotion = ' ';
    bool isCastle = false;
    bool isEnPassant = false;
    Move() = default;

    Move(int fr, int fc, int tr, int tc) : fromRow(fr), fromCol(fc), toRow(tr), toCol(tc) {}

    string toString() const;
};