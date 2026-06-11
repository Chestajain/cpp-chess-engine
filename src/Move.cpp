#include "Move.h"
#include <string>

using namespace std;

string Move::toString() const {
    string s = "";
    s += (char)('a' + fromCol);
    s += (char)('8' - fromRow); // Row 0 is Rank 8, Row 7 is Rank 1
    s += (char)('a' + toCol);
    s += (char)('8' - toRow);
    if (promotion != ' ') s += promotion;
    return s;
}