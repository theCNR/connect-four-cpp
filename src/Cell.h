#ifndef CELL_H
#define CELL_H

#include <iostream>

namespace oophw4 {

    class Cell {
    private:
        char column;
        int row;
        char state;

    public:
        Cell();
        Cell(char col, int row, char st);

        char getColumn() const;
        int getRow() const;
        char getState() const;

        void setColumn(char c);
        void setRow(int r);
        void setState(char s);

        bool operator==(const Cell& other) const;
        bool operator!=(const Cell& other) const;

        Cell& operator++();
        Cell operator++(int);
        Cell& operator--();
        Cell operator--(int);

        friend std::ostream& operator<<(std::ostream& os, const Cell& c);
        friend std::istream& operator>>(std::istream& is, Cell& c);
    };

}

#endif