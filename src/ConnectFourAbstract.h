#ifndef CONNECTFOURABSTRACT_H
#define CONNECTFOURABSTRACT_H

#include <string>
#include <vector>
#include "Cell.h"

namespace oophw4 {

    class ConnectFourAbstract {
    protected:
        typedef std::vector<std::vector<Cell> > Board;

        Board board;
        int rows;
        int cols;

        void allocateBoard(int r, int c);
        bool isBoardFull() const;
        int findAvailableRow(int col) const;
        int chooseComputerColumn(char computerSymbol, char humanSymbol);
        bool placeMove(const Cell& move, int& row, int& col);
        void printBoardContents() const;
        char checkDirection(int rowStep, int colStep) const;
        static bool isPlayerSymbol(char symbol);

        virtual void onBoardReset();

    public:
        enum { MAX_ROWS = 1000, MAX_COLUMNS = 26 };

        ConnectFourAbstract();
        ConnectFourAbstract(int r, int c);
        virtual ~ConnectFourAbstract();

        virtual void play() = 0;
        virtual void play(const Cell& c) = 0;

        virtual bool isGameEnded() const = 0;
        virtual void printBoard() const = 0;
        virtual char checkWinner() const = 0;

        virtual void playGame();
        virtual char undo();
        virtual void computerMove(char computerSymbol, char humanSymbol);

        bool loadFromFile(const std::string& filename);
        bool saveToFile(const std::string& filename) const;

        int getWidth() const { return cols; }
        int getHeight() const { return rows; }
    };

}

#endif
