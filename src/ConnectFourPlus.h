#ifndef CONNECTFOURPLUS_H
#define CONNECTFOURPLUS_H

#include "ConnectFourAbstract.h"

namespace oophw4 {

    class ConnectFourPlus : public ConnectFourAbstract {
    private:
        char checkHorizontal() const;
        char checkVertical() const;

    public:
        ConnectFourPlus();
        ConnectFourPlus(int r, int c);

        void play() override;
        void play(const Cell& c) override;

        bool isGameEnded() const override;
        char checkWinner() const override;
        void printBoard() const override;
    };

}

#endif