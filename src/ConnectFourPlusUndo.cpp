#include "ConnectFourPlusUndo.h"

#include <iostream>

namespace oophw4 {

    ConnectFourPlusUndo::ConnectFourPlusUndo()
        : ConnectFourPlus(), history() {
    }

    ConnectFourPlusUndo::ConnectFourPlusUndo(int r, int c)
        : ConnectFourPlus(r, c), history() {
    }

    void ConnectFourPlusUndo::onBoardReset() {
        history.clear();
    }

    void ConnectFourPlusUndo::play(const Cell& userMove) {
        int row = 0;
        int col = 0;
        // Reserve before mutating the board so allocation failure cannot leave
        // a move without a matching undo record.
        history.reserve(history.size() + 1);
        if (!placeMove(userMove, row, col))
            return;

        history.push_back(Move(row, col, userMove.getState()));
    }

    void ConnectFourPlusUndo::computerMove(
        char computerSymbol, char humanSymbol) {
        const int col = chooseComputerColumn(computerSymbol, humanSymbol);
        if (col == -1) {
            std::cout << "Computer has no valid move.\n";
            return;
        }

        const int row = findAvailableRow(col);
        // Keep board state and history atomic if the vector needs to grow.
        history.reserve(history.size() + 1);
        board[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)]
            .setState(computerSymbol);
        history.push_back(Move(row, col, computerSymbol));

        std::cout << "Computer played at column "
            << static_cast<char>('A' + col)
            << ", row " << row + 1 << "\n";
    }

    char ConnectFourPlusUndo::undo() {
        if (history.empty()) {
            std::cout << "No moves to undo.\n";
            return '\0';
        }

        const Move last = history.back();
        history.pop_back();

        board[static_cast<std::size_t>(last.row)]
             [static_cast<std::size_t>(last.col)].setState('.');

        std::cout << "Undo: move at column "
            << static_cast<char>('A' + last.col)
            << ", row " << last.row + 1
            << " has been removed.\n";

        return last.symbol;
    }

}
