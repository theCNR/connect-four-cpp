#ifndef CONNECTFOURPLUSUNDO_H
#define CONNECTFOURPLUSUNDO_H

#include <vector>
#include "ConnectFourPlus.h"

namespace oophw4 {

    class ConnectFourPlusUndo : public ConnectFourPlus {
    private:
        struct Move {
            int row;
            int col;
            char symbol;

            Move(int moveRow, int moveCol, char moveSymbol)
                : row(moveRow), col(moveCol), symbol(moveSymbol) {
            }
        };

        std::vector<Move> history;

    protected:
        void onBoardReset() override;

    public:
        ConnectFourPlusUndo();
        ConnectFourPlusUndo(int r, int c);

        void play(const Cell& c) override;
        void computerMove(char computerSymbol, char humanSymbol) override;
        char undo() override;
    };

}

#endif
