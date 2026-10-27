#include "ConnectFourDiag.h"

#include <iostream>

namespace oophw4 {

    ConnectFourDiag::ConnectFourDiag()
        : ConnectFourAbstract() {
    }

    ConnectFourDiag::ConnectFourDiag(int r, int c)
        : ConnectFourAbstract(r, c) {
    }

    void ConnectFourDiag::play() {
        computerMove('C', 'X');
    }

    void ConnectFourDiag::play(const Cell& userMove) {
        int row = 0;
        int col = 0;
        placeMove(userMove, row, col);
    }

    bool ConnectFourDiag::isGameEnded() const {
        return checkWinner() != 'N' || isBoardFull();
    }

    char ConnectFourDiag::checkWinner() const {
        const char downRight = checkDiagonal1();
        if (downRight != 'N')
            return downRight;
        return checkDiagonal2();
    }

    char ConnectFourDiag::checkDiagonal1() const {
        return checkDirection(1, 1);
    }

    char ConnectFourDiag::checkDiagonal2() const {
        return checkDirection(1, -1);
    }

    void ConnectFourDiag::printBoard() const {
        printBoardContents();
    }

}
