#include "Board.h"
#include <iostream>
#include <cctype>
#include <algorithm>
#include<string>
#include<vector>
using namespace std;

Board::Board() {
    reset();
}

void Board::loadFromFen(const std::string& fen) {
    // 1. Clear the board completely
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            board[r][c] = Piece('.', true);
        }
    }

    // 2. Clear history stack
    while (!history.empty()) {
        history.pop();
    }

    // 3. Parse the FEN string split by spaces
    // A standard FEN looks like: "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"
    size_t spacePos = fen.find(' ');
    std::string piecesPart = (spacePos == std::string::npos) ? fen : fen.substr(0, spacePos);

    int r = 0;
    int c = 0;
    for (char ch : piecesPart) {
        if (ch == '/') {
            r++;
            c = 0;
        } else if (isdigit(ch)) {
            c += (ch - '0'); // Skip empty squares
        } else {
            bool white = isupper(ch);
            board[r][c] = Piece(tolower(ch), white);
            c++;
        }
    }

    // 4. Parse active color (whose turn it is)
    if (spacePos != std::string::npos && spacePos + 1 < fen.length()) {
        char activeColor = fen[spacePos + 1];
        whiteToMove = (activeColor == 'w');
    } else {
        whiteToMove = true;
    }

    // Defaults for castling and en passant for now to keep it simple
    whiteCastleKing = true;
    whiteCastleQueen = true;
    blackCastleKing = true;
    blackCastleQueen = true;
    epRow = -1;
    epCol = -1;
}

void Board::reset() {

    string setup[8] = {"rnbqkbnr", "pppppppp", "........", "........", "........", "........", "PPPPPPPP", "RNBQKBNR"};
    for(int r=0; r<8; r++) {
        for(int c=0; c<8; c++) {
            char piece = setup[r][c];
            if (piece == '.') {
                board[r][c] = Piece('.', true);
            }
            else {
                bool white = isupper(piece);
                board[r][c] = Piece(
                    tolower(piece),
                    white
                );
            }
        }
    }

    whiteToMove = true;
    whiteCastleKing = true;
    whiteCastleQueen = true;
    blackCastleKing = true;
    blackCastleQueen = true;

    epRow = -1;
    epCol = -1;

    while (!history.empty())
        history.pop();
}

bool Board::inBounds(int r, int c) const {
    return r >= 0 && r < 8 && c >= 0 && c < 8;
}

void Board::print() const {
    cout << "\n";
    for (int r = 0; r < 8; r++) {
        cout << (8 - r) << " ";
        for (int c = 0; c < 8; c++) {
            Piece p = board[r][c];
            if (p.type == '.') {
                cout << ". ";
            }
            else {
                char symbol = p.type;
                if (p.white)
                    symbol = toupper(symbol);
                cout << symbol << " ";
            }
        }
        cout << "\n";
    }
    cout << "  a b c d e f g h\n\n";

    if (whiteToMove)
        cout << "White to move\n";
    else
        cout << "Black to move\n";
}

void Board::generatePawnMoves(vector<Move>& moves, int r, int c) {
    Piece pawn = board[r][c];
    int direction = pawn.white ? -1 : 1;
    int startRow = pawn.white ? 6 : 1;
    int promotionRow = pawn.white ? 0 : 7;
    int nextRow = r + direction;

    if (inBounds(nextRow, c) &&
        board[nextRow][c].type == '.') {
        Move move(r, c, nextRow, c);
        if (nextRow == promotionRow)
            move.promotion = 'q';
        moves.push_back(move);

        if (r == startRow &&
            board[r + 2 * direction][c].type == '.') {
            moves.push_back(
                Move(r, c, r+2*direction, c)
            );
        }
    }
    for (int dc : {-1, 1}) {
        int nr = r + direction;
        int nc = c + dc;
        if (!inBounds(nr, nc)) continue;

        if (board[nr][nc].type != '.' &&
            board[nr][nc].white != pawn.white) {
            Move move(r, c, nr, nc);
            if (nr == promotionRow) move.promotion = 'q';
            moves.push_back(move);
        }
        if (nr == epRow && nc == epCol) {
            Move move(r, c, nr, nc);
            move.isEnPassant = true;
            moves.push_back(move);
        }
    }
}

void Board::generateKnightMoves(vector<Move>& moves, int r,int c) {
    int dr[8] = {-2, -2, -1, -1,1,  1,  2,  2};

    int dc[8] = {-1,  1, -2,  2, -2,  2, -1,  1};

    for (int i = 0; i < 8; i++) {
        int nr = r + dr[i];
        int nc = c + dc[i];
        if (!inBounds(nr, nc))
            continue;
        if (board[nr][nc].type == '.' ||
            board[nr][nc].white != board[r][c].white) {
            moves.push_back(
                Move(r, c, nr, nc)
            );
        }
    }
}

void Board::generateSlidingMoves(vector<Move>& moves,int r,int c,const std::vector<std::pair<int,int>>& dirs) {

    for (auto [dr, dc] : dirs) {
        int nr = r + dr;
        int nc = c + dc;

        while (inBounds(nr, nc)) {
            if (board[nr][nc].type == '.') {
                moves.push_back(
                    Move(r, c, nr, nc)
                );
            }
            else {
                if (board[nr][nc].white != board[r][c].white) {
                    moves.push_back(
                        Move(r, c, nr, nc)
                    );
                }
                break;
            }
            nr += dr;
            nc += dc;
        }
    }
}

void Board::generateKingMoves(vector<Move>& moves, int r, int c) {
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) continue;
            int nr = r + dr;
            int nc = c + dc;
            if (!inBounds(nr, nc)) continue;
            if (board[nr][nc].type == '.' ||
                board[nr][nc].white != board[r][c].white) {
                moves.push_back(
                    Move(r, c, nr, nc)
                );
            }
        }
    }
}

vector<Move> Board::generatePseudoMoves() {
    vector<Move> moves;
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            Piece p = board[r][c];
            if (p.type == '.') continue;
            if (p.white != whiteToMove) continue;

            switch (p.type) {
                case 'p':
                    generatePawnMoves(moves, r, c);
                    break;
                case 'n':
                    generateKnightMoves(moves, r, c);
                    break;
                case 'b':
                    generateSlidingMoves(moves,r,c,{{1,1},{1,-1},{-1,1},{-1,-1}});
                    break;
                case 'r':
                    generateSlidingMoves(moves,r,c,{{1,0},{-1,0},{0,1},{0,-1}});
                    break;
                case 'q':
                    generateSlidingMoves(moves,r,c,{{1,1},{1,-1},{-1,1},{-1,-1},{1,0},{-1,0},{0,1},{0,-1}});
                    break;
                case 'k':
                    generateKingMoves(moves, r, c);
                    break;
            }
        }
    }
    return moves;
}

vector<Move> Board::generateLegalMoves() {
    vector<Move> legalMoves;
    vector<Move> pseudo = generatePseudoMoves();
    for (const auto& move : pseudo) {
        makeMove(move);
        bool illegal = inCheck(!whiteToMove);
        undoMove();
        if (!illegal)
            legalMoves.push_back(move);
    }
    return legalMoves;
}

bool Board::makeMove(const Move& move) {
    UndoState state;

    state.move = move;
    state.captured = board[move.toRow][move.toCol];

    state.whiteToMove = whiteToMove;
    state.whiteCastleKing = whiteCastleKing;
    state.whiteCastleQueen = whiteCastleQueen;

    state.blackCastleKing = blackCastleKing;
    state.blackCastleQueen = blackCastleQueen;

    state.epRow = epRow;
    state.epCol = epCol;

    history.push(state);

    Piece movingPiece =
        board[move.fromRow][move.fromCol];

    board[move.toRow][move.toCol] =
        movingPiece;

    board[move.fromRow][move.fromCol] =
        Piece('.', true);

    if (move.promotion != ' ') {
        board[move.toRow][move.toCol].type =move.promotion;
    }
    
    if (move.isEnPassant) {
        int pawnRow = movingPiece.white ? move.toRow + 1 : move.toRow - 1;
        board[pawnRow][move.toCol] = Piece('.', true);
    }

    epRow = -1;
    epCol = -1;

    if (movingPiece.type == 'p' && abs(move.toRow - move.fromRow) == 2) {
        epRow = (move.fromRow + move.toRow) / 2;
        epCol = move.fromCol;
    }
    whiteToMove = !whiteToMove;
    return true;
}

void Board::undoMove() {
    if (history.empty())
        return;
    UndoState state = history.top();
    history.pop();
    Move move = state.move;

    Piece moved = board[move.toRow][move.toCol];
    board[move.fromRow][move.fromCol] = moved;

    board[move.toRow][move.toCol] =
        state.captured;
    if (move.promotion != ' ') {
        board[move.fromRow][move.fromCol].type ='p';
    }

    if (move.isEnPassant) {
        bool white = board[move.fromRow][move.fromCol].white;
        int pawnRow = white ? move.toRow + 1 : move.toRow - 1;

        board[pawnRow][move.toCol] = Piece('p', !white);
    }

    whiteToMove = state.whiteToMove;

    whiteCastleKing = state.whiteCastleKing;
    whiteCastleQueen = state.whiteCastleQueen;

    blackCastleKing = state.blackCastleKing;
    blackCastleQueen = state.blackCastleQueen;

    epRow = state.epRow;
    epCol = state.epCol;
}

bool Board::isSquareAttacked(int row, int col, bool byWhite) {
    bool originalTurn = whiteToMove;
    whiteToMove = byWhite;
    auto attacks = generatePseudoMoves();
    whiteToMove = originalTurn;

    for (const auto& move : attacks) {
        if (move.toRow == row &&
            move.toCol == col) {
            return true;
        }
    }
    return false;
}

bool Board::inCheck(bool white) {
    for (int r = 0; r <8; r++) {
        for (int c = 0; c< 8; c++) {
            if (board[r][c].type == 'k' &&
                board[r][c].white == white) {
                return isSquareAttacked(r,c,!white );
            }
        }
    }
    return false;
}

bool Board::isCheckmate() {
    return inCheck(whiteToMove) && generateLegalMoves().empty();
}

bool Board::isStalemate() {
    return !inCheck(whiteToMove) && generateLegalMoves().empty();
}