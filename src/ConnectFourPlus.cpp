#include "ConnectFourPlus.h"

#include <iostream>

namespace oophw4 {

    ConnectFourPlus::ConnectFourPlus()
        : ConnectFourAbstract() {
    }

    ConnectFourPlus::ConnectFourPlus(int r, int c)
        : ConnectFourAbstract(r, c) {
    }

    void ConnectFourPlus::play() {
        computerMove('C', 'X');
    }

    void ConnectFourPlus::play(const Cell& userMove) {
        int row = 0;
        int col = 0;
        placeMove(userMove, row, col);
    }

    bool ConnectFourPlus::isGameEnded() const {
        return checkWinner() != 'N' || isBoardFull();
    }

    char ConnectFourPlus::checkWinner() const {
        const char horizontal = checkHorizontal();
        if (horizontal != 'N')
            return horizontal;
        return checkVertical();
    }

    char ConnectFourPlus::checkHorizontal() const {
        return checkDirection(0, 1);
    }

    char ConnectFourPlus::checkVertical() const {
        return checkDirection(1, 0);
    }

    void ConnectFourPlus::printBoard() const {
        printBoardContents();
    }

}
