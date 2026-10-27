#include "ConnectFourAbstract.h"

#include <algorithm>
#include <cctype>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>

namespace oophw4 {
namespace {

    std::mt19937& randomEngine() {
        static std::mt19937 engine(static_cast<unsigned>(std::time(NULL)));
        return engine;
    }

    bool containsOnlyWhitespace(const std::string& text) {
        return text.find_first_not_of(" \t\r") == std::string::npos;
    }

    void discardLine(std::istream& input) {
        input.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    }

}

    ConnectFourAbstract::ConnectFourAbstract()
        : board(), rows(0), cols(0) {
        allocateBoard(5, 5);
    }

    ConnectFourAbstract::ConnectFourAbstract(int r, int c)
        : board(), rows(0), cols(0) {
        allocateBoard(r, c);
    }

    ConnectFourAbstract::~ConnectFourAbstract() {
    }

    void ConnectFourAbstract::allocateBoard(int r, int c) {
        if (r < 4 || r > MAX_ROWS || c < 4 || c > MAX_COLUMNS) {
            throw std::invalid_argument(
                "Board dimensions must be between 4x4 and 1000x26.");
        }

        Board newBoard(static_cast<std::size_t>(r),
            std::vector<Cell>(static_cast<std::size_t>(c)));

        for (int row = 0; row < r; ++row) {
            for (int col = 0; col < c; ++col) {
                newBoard[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)]
                    = Cell(static_cast<char>('A' + col), row + 1, '.');
            }
        }

        board.swap(newBoard);
        rows = r;
        cols = c;
        onBoardReset();
    }

    void ConnectFourAbstract::onBoardReset() {
    }

    int ConnectFourAbstract::findAvailableRow(int col) const {
        if (col < 0 || col >= cols)
            return -1;

        for (int row = rows - 1; row >= 0; --row) {
            if (board[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)]
                    .getState() == '.') {
                return row;
            }
        }
        return -1;
    }

    bool ConnectFourAbstract::isBoardFull() const {
        if (rows == 0 || cols == 0)
            return true;

        for (int col = 0; col < cols; ++col) {
            if (board[0][static_cast<std::size_t>(col)].getState() == '.')
                return false;
        }
        return true;
    }

    bool ConnectFourAbstract::isPlayerSymbol(char symbol) {
        return symbol == 'X' || symbol == 'O' || symbol == 'C';
    }

    bool ConnectFourAbstract::placeMove(const Cell& move, int& row, int& col) {
        char columnLetter = move.getColumn();
        if (columnLetter >= 'a' && columnLetter <= 'z')
            columnLetter = static_cast<char>(columnLetter - 'a' + 'A');

        col = columnLetter - 'A';
        if (col < 0 || col >= cols) {
            std::cout << "Invalid column.\n";
            return false;
        }
        if (!isPlayerSymbol(move.getState())) {
            std::cout << "Invalid player symbol.\n";
            return false;
        }

        row = findAvailableRow(col);
        if (row == -1) {
            std::cout << "This column is full.\n";
            return false;
        }

        board[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)]
            .setState(move.getState());
        std::cout << "Player played at column " << columnLetter
            << ", row " << row + 1 << "\n";
        return true;
    }

    void ConnectFourAbstract::printBoardContents() const {
        std::cout << "   ";
        for (int col = 0; col < cols; ++col)
            std::cout << static_cast<char>('A' + col) << " ";
        std::cout << "\n";

        const int rowWidth = static_cast<int>(std::to_string(rows).size());
        for (int row = 0; row < rows; ++row) {
            std::cout << std::setw(rowWidth) << row + 1 << " ";
            for (int col = 0; col < cols; ++col) {
                std::cout << board[static_cast<std::size_t>(row)]
                                  [static_cast<std::size_t>(col)] << " ";
            }
            std::cout << "\n";
        }
    }

    char ConnectFourAbstract::checkDirection(int rowStep, int colStep) const {
        for (int row = 0; row < rows; ++row) {
            for (int col = 0; col < cols; ++col) {
                const char symbol =
                    board[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)]
                        .getState();

                if (!isPlayerSymbol(symbol))
                    continue;

                const int endRow = row + 3 * rowStep;
                const int endCol = col + 3 * colStep;
                if (endRow < 0 || endRow >= rows || endCol < 0 || endCol >= cols)
                    continue;

                bool matches = true;
                for (int offset = 1; offset < 4; ++offset) {
                    if (board[static_cast<std::size_t>(row + offset * rowStep)]
                             [static_cast<std::size_t>(col + offset * colStep)]
                                 .getState() != symbol) {
                        matches = false;
                        break;
                    }
                }

                if (matches)
                    return symbol;
            }
        }
        return 'N';
    }

    int ConnectFourAbstract::chooseComputerColumn(
        char computerSymbol, char humanSymbol) {
        for (int col = 0; col < cols; ++col) {
            const int row = findAvailableRow(col);
            if (row == -1)
                continue;

            Cell& target = board[static_cast<std::size_t>(row)]
                                [static_cast<std::size_t>(col)];
            const char previous = target.getState();
            target.setState(computerSymbol);
            const char winner = checkWinner();
            target.setState(previous);

            if (winner == computerSymbol)
                return col;
        }

        for (int col = 0; col < cols; ++col) {
            const int row = findAvailableRow(col);
            if (row == -1)
                continue;

            Cell& target = board[static_cast<std::size_t>(row)]
                                [static_cast<std::size_t>(col)];
            const char previous = target.getState();
            target.setState(humanSymbol);
            const char winner = checkWinner();
            target.setState(previous);

            if (winner == humanSymbol)
                return col;
        }

        int availableCount = 0;
        for (int col = 0; col < cols; ++col) {
            if (findAvailableRow(col) != -1)
                ++availableCount;
        }

        if (availableCount == 0)
            return -1;

        std::uniform_int_distribution<int> distribution(0, availableCount - 1);
        int target = distribution(randomEngine());
        for (int col = 0; col < cols; ++col) {
            if (findAvailableRow(col) != -1) {
                if (target == 0)
                    return col;
                --target;
            }
        }

        return -1;
    }

    void ConnectFourAbstract::computerMove(char computerSymbol, char humanSymbol) {
        const int col = chooseComputerColumn(computerSymbol, humanSymbol);
        if (col == -1) {
            std::cout << "Computer has no valid move.\n";
            return;
        }

        const int row = findAvailableRow(col);
        board[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)]
            .setState(computerSymbol);

        std::cout << "Computer played at column "
            << static_cast<char>('A' + col)
            << ", row " << row + 1 << "\n";
    }

    bool ConnectFourAbstract::loadFromFile(const std::string& filename) {
        std::ifstream file(filename.c_str());
        if (!file) {
            std::cerr << "Could not open save file: " << filename << "\n";
            return false;
        }

        int loadedRows = 0;
        int loadedCols = 0;
        if (!(file >> loadedRows >> loadedCols)) {
            std::cerr << "Invalid save file: expected board dimensions first.\n";
            return false;
        }

        if (loadedRows < 4 || loadedRows > MAX_ROWS ||
            loadedCols < 4 || loadedCols > MAX_COLUMNS) {
            std::cerr << "Invalid save file: dimensions must be between 4x4 and 1000x26.\n";
            return false;
        }

        std::string line;
        std::getline(file, line);
        if (!containsOnlyWhitespace(line)) {
            std::cerr << "Invalid save file: unexpected text after dimensions.\n";
            return false;
        }

        Board loadedBoard(static_cast<std::size_t>(loadedRows),
            std::vector<Cell>(static_cast<std::size_t>(loadedCols)));

        for (int row = 0; row < loadedRows; ++row) {
            if (!std::getline(file, line)) {
                std::cerr << "Invalid save file: missing board row " << row + 1 << ".\n";
                return false;
            }
            if (!line.empty() && line[line.size() - 1] == '\r')
                line.erase(line.size() - 1);

            if (static_cast<int>(line.size()) != loadedCols) {
                std::cerr << "Invalid save file: row " << row + 1
                    << " must contain exactly " << loadedCols << " cells.\n";
                return false;
            }

            for (int col = 0; col < loadedCols; ++col) {
                const char symbol = line[static_cast<std::size_t>(col)];
                if (symbol != '.' && !isPlayerSymbol(symbol)) {
                    std::cerr << "Invalid save file: unsupported cell symbol.\n";
                    return false;
                }

                loadedBoard[static_cast<std::size_t>(row)]
                           [static_cast<std::size_t>(col)] =
                    Cell(static_cast<char>('A' + col), row + 1, symbol);
            }
        }

        for (int col = 0; col < loadedCols; ++col) {
            bool emptyBelowPiece = false;
            for (int row = loadedRows - 1; row >= 0; --row) {
                const char symbol = loadedBoard[static_cast<std::size_t>(row)]
                                               [static_cast<std::size_t>(col)]
                                                   .getState();
                if (symbol == '.') {
                    emptyBelowPiece = true;
                }
                else if (emptyBelowPiece) {
                    std::cerr << "Invalid save file: pieces must be supported by the column.\n";
                    return false;
                }
            }
        }

        while (std::getline(file, line)) {
            if (!containsOnlyWhitespace(line)) {
                std::cerr << "Invalid save file: unexpected data after the board.\n";
                return false;
            }
        }
        if (file.bad()) {
            std::cerr << "Could not read save file: " << filename << "\n";
            return false;
        }

        board.swap(loadedBoard);
        rows = loadedRows;
        cols = loadedCols;
        onBoardReset();

        std::cout << "Game successfully loaded from file: "
            << filename << " (" << rows << "x" << cols << ").\n";
        return true;
    }

    bool ConnectFourAbstract::saveToFile(const std::string& filename) const {
        std::ofstream file(filename.c_str());
        if (!file) {
            std::cerr << "Could not open save file for writing: " << filename << "\n";
            return false;
        }

        file << rows << " " << cols << "\n";
        for (int row = 0; row < rows; ++row) {
            for (int col = 0; col < cols; ++col) {
                file << board[static_cast<std::size_t>(row)]
                             [static_cast<std::size_t>(col)].getState();
            }
            file << "\n";
        }

        file.close();
        if (!file) {
            std::cerr << "Could not finish writing save file: " << filename << "\n";
            return false;
        }

        std::cout << "Game saved to file: " << filename << "\n";
        return true;
    }

    char ConnectFourAbstract::undo() {
        std::cout << "Undo is not supported in this game mode.\n";
        return '\0';
    }

    void ConnectFourAbstract::playGame() {
        std::cout << "Current default board size is " << rows << "x" << cols << ".\n";
        std::cout << "Do you want to change the board size? (Y/N): ";

        char answer = 'N';
        if (!(std::cin >> answer)) {
            if (std::cin.eof())
                return;
            std::cin.clear();
            discardLine(std::cin);
        }

        if (answer == 'Y' || answer == 'y') {
            while (true) {
                int requestedRows = 0;
                int requestedCols = 0;
                std::cout << "Enter board height and width (4-1000 rows, 4-26 columns): ";

                if (!(std::cin >> requestedRows >> requestedCols)) {
                    if (std::cin.eof())
                        return;
                    std::cout << "Invalid input. Enter two whole numbers.\n";
                    std::cin.clear();
                    discardLine(std::cin);
                    continue;
                }

                if (requestedRows < 4 || requestedRows > MAX_ROWS ||
                    requestedCols < 4 || requestedCols > MAX_COLUMNS) {
                    std::cout << "Invalid dimensions. Rows must be 4-1000 and "
                        << "columns 4-26.\n";
                    continue;
                }

                try {
                    allocateBoard(requestedRows, requestedCols);
                }
                catch (const std::exception& error) {
                    std::cout << "Could not allocate that board: "
                        << error.what() << "\n";
                    continue;
                }
                break;
            }
        }

        int matchType = 0;
        while (matchType != 1 && matchType != 2) {
            std::cout << "Select match type:\n";
            std::cout << "1 - Player vs Player\n";
            std::cout << "2 - Player vs Computer\n";
            std::cout << "Choice: ";

            if (!(std::cin >> matchType)) {
                if (std::cin.eof())
                    return;
                std::cout << "Invalid choice. Enter 1 or 2.\n";
                std::cin.clear();
                discardLine(std::cin);
                matchType = 0;
            }
            else if (matchType != 1 && matchType != 2) {
                std::cout << "Invalid choice. Enter 1 or 2.\n";
            }
        }

        const bool computerEnabled = matchType == 2;
        const char humanSymbol = 'X';
        const char computerSymbol = 'C';
        char currentPlayer = 'X';
        std::string command;

        while (true) {
            const char winnerBeforeTurn = checkWinner();
            if (winnerBeforeTurn != 'N') {
                printBoard();
                const char winnerNumber = winnerBeforeTurn == 'X' ? '1' :
                    (winnerBeforeTurn == 'O' ? '2' : 'C');
                std::cout << "\nPlayer " << winnerNumber
                    << " (" << winnerBeforeTurn << ") WINS!\n";
                break;
            }
            if (isBoardFull()) {
                printBoard();
                std::cout << "\nGame is a draw!\n";
                break;
            }

            printBoard();
            const char playerNumber = !computerEnabled
                ? (currentPlayer == 'X' ? '1' : '2')
                : (currentPlayer == humanSymbol ? '1' : 'C');

            std::cout << "\nPlayer " << playerNumber
                << " (" << currentPlayer << ") turn.\n";

            if (computerEnabled && currentPlayer == computerSymbol) {
                computerMove(computerSymbol, humanSymbol);
                currentPlayer = humanSymbol;
                continue;
            }

            std::cout << "Enter column letter (A-Z), or:\n";
            std::cout << "  SAVE filename\n";
            std::cout << "  LOAD filename\n";
            std::cout << "  UNDO\n";
            std::cout << "  Q (quit)\n";
            std::cout << "> ";

            if (!(std::cin >> command)) {
                if (std::cin.eof())
                    break;
                std::cin.clear();
                discardLine(std::cin);
                std::cout << "Invalid input.\n";
                continue;
            }

            std::string upperCommand = command;
            std::transform(upperCommand.begin(), upperCommand.end(),
                upperCommand.begin(), [](unsigned char ch) {
                    return static_cast<char>(std::toupper(ch));
                });

            if (upperCommand == "Q") {
                std::cout << "Exiting game...\n";
                break;
            }
            else if (upperCommand == "SAVE" || upperCommand == "LOAD") {
                std::string filename;
                if (!(std::cin >> filename)) {
                    if (std::cin.eof())
                        break;
                    std::cin.clear();
                    discardLine(std::cin);
                    std::cout << "File name not provided.\n";
                    continue;
                }

                if (upperCommand == "SAVE") {
                    saveToFile(filename);
                }
                else if (loadFromFile(filename)) {
                    currentPlayer = humanSymbol;
                }
                continue;
            }
            else if (upperCommand == "UNDO") {
                if (!computerEnabled) {
                    const char undoneSymbol = undo();
                    if (undoneSymbol == 'X' || undoneSymbol == 'O')
                        currentPlayer = undoneSymbol;
                }
                else {
                    const char undoneComputer = undo();
                    if (undoneComputer == computerSymbol) {
                        const char undoneHuman = undo();
                        currentPlayer = humanSymbol;
                        if (undoneHuman == humanSymbol) {
                            std::cout << "Human and computer moves undone.\n";
                        }
                        else {
                            std::cout << "Computer move undone; human turn restored.\n";
                        }
                    }
                    else if (undoneComputer == humanSymbol) {
                        currentPlayer = humanSymbol;
                        std::cout << "Human move undone; human turn restored.\n";
                    }
                }
                continue;
            }

            if (upperCommand.size() != 1 ||
                upperCommand[0] < 'A' || upperCommand[0] > 'Z') {
                std::cout << "Invalid command.\n";
                continue;
            }

            const int col = upperCommand[0] - 'A';
            if (col < 0 || col >= cols) {
                std::cout << "Invalid column.\n";
                continue;
            }
            if (findAvailableRow(col) == -1) {
                std::cout << "This column is full.\n";
                continue;
            }

            Cell move;
            move.setColumn(upperCommand[0]);
            move.setState(currentPlayer);
            play(move);

            const char winner = checkWinner();
            if (winner != 'N') {
                printBoard();
                const char winnerNumber = winner == 'X' ? '1' :
                    (winner == 'O' ? '2' : 'C');
                std::cout << "\nPlayer " << winnerNumber
                    << " (" << winner << ") WINS!\n";
                break;
            }
            if (isBoardFull()) {
                printBoard();
                std::cout << "\nGame is a draw!\n";
                break;
            }

            if (!computerEnabled) {
                currentPlayer = currentPlayer == 'X' ? 'O' : 'X';
            }
            else {
                currentPlayer = currentPlayer == humanSymbol
                    ? computerSymbol : humanSymbol;
            }
        }
    }

}
