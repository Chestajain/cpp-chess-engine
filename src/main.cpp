#include <iostream>
#include <string>
#include <vector>
#include "Board.h"
#include "AI.h"

using namespace std;

Move parseMove(const std::string& s) {
    int fromCol = s[0] - 'a';
    int fromRow = 8 - (s[1] - '0');
    int toCol = s[2] - 'a';
    int toRow = 8 - (s[3] - '0');
    Move move(fromRow, fromCol, toRow, toCol);
    if (s.size() == 5) {
        move.promotion = tolower(s[4]);
    }
    return move;
}

bool isMoveLegal(const Move& move, const std::vector<Move>& legalMoves) {
    for (const auto& m : legalMoves) {
        if (m.fromRow == move.fromRow && m.fromCol == move.fromCol && m.toRow == move.toRow && m.toCol == move.toCol && m.promotion == move.promotion) return true;
    }
    return false;
}

int main() {
    Board board;
    AI ai;
    cout << "C++ Chess Engine\n";
    while (true) {
        board.print();
        if (board.isCheckmate()) {
            if (board.whiteToMove)
                cout << "Black wins by checkmate!\n";
            else
                cout << "White wins by checkmate!\n";
            break;
        }
        if (board.isStalemate()) {
            cout << "Game drawn by stalemate.\n";
            break;
        }

        if (board.whiteToMove) {
            vector<Move> legalMoves = board.generateLegalMoves();

            string input;

            cout << "Your move: ";
            cin >> input;
            if (input == "quit" || input == "exit") {
                cout << "Exiting game...\n";
                break;
            }
            if (input == "undo") {
                board.undoMove();
                if (!board.history.empty()) board.undoMove();
                continue;
            }
            if (input.length() < 4 || input.length() > 5) {
                cout << "Invalid move format.\n";
                continue;
            }

            Move move = parseMove(input);

            if (!isMoveLegal(move, legalMoves)) {
                cout << "Illegal move.\n";
                continue;
            }

            board.makeMove(move);
        }

        // AI move
        else {
            Move bestMove = ai.findBestMove(board, 4);
            cout << "AI plays: "<< bestMove.toString()<< "\n\n";
            board.makeMove(bestMove);
        }
    }
    return 0;
}