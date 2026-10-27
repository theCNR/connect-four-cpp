#include "Cell.h"

namespace oophw4 {

    Cell::Cell() : column('A'), row(1), state('.') {
    }

    Cell::Cell(char col, int r, char st)
        : column(col), row(r), state(st) {
    }

    char Cell::getColumn() const { return column; }
    int Cell::getRow() const { return row; }
    char Cell::getState() const { return state; }

    void Cell::setColumn(char c) { column = c; }
    void Cell::setRow(int r) { row = r; }
    void Cell::setState(char s) { state = s; }

    bool Cell::operator==(const Cell& other) const {
        return column == other.column &&
            row == other.row &&
            state == other.state;
    }

    bool Cell::operator!=(const Cell& other) const {
        return !(*this == other);
    }

    Cell& Cell::operator++() {
        if (state == '.') state = 'X';
        else if (state == 'X') state = 'O';
        else state = '.';
        return *this;
    }

    Cell Cell::operator++(int) {
        Cell previous = *this;
        ++(*this);
        return previous;
    }

    Cell& Cell::operator--() {
        if (state == '.') state = 'O';
        else if (state == 'O') state = 'X';
        else state = '.';
        return *this;
    }

    Cell Cell::operator--(int) {
        Cell previous = *this;
        --(*this);
        return previous;
    }

    std::ostream& operator<<(std::ostream& os, const Cell& cell) {
        return os << cell.state;
    }

    std::istream& operator>>(std::istream& is, Cell& cell) {
        char symbol;
        if (!(is >> symbol))
            return is;

        if (symbol != '.' && symbol != 'X' && symbol != 'O' && symbol != 'C') {
            is.setstate(std::ios::failbit);
            return is;
        }

        cell.state = symbol;
        return is;
    }

}