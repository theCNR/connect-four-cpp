#ifndef CONNECTFOURDIAG_H
#define CONNECTFOURDIAG_H

#include "ConnectFourAbstract.h"

namespace oophw4 {

    class ConnectFourDiag : public ConnectFourAbstract {
    private:
        char checkDiagonal1() const;
        char checkDiagonal2() const;

    public:
        ConnectFourDiag();
        ConnectFourDiag(int r, int c);

        void play() override;
        void play(const Cell& c) override;

        bool isGameEnded() const override;
        char checkWinner() const override;
        void printBoard() const override;
    };

}

#endif