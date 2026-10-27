#include <cstdio>
#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Cell.h"
#include "ConnectFourDiag.h"
#include "ConnectFourPlus.h"
#include "ConnectFourPlusUndo.h"

using namespace oophw4;

namespace {

    int checks = 0;

    void expect(bool condition, const std::string& message) {
        ++checks;
        if (!condition)
            throw std::runtime_error(message);
    }

    void put(ConnectFourAbstract& game, int col, char symbol) {
        Cell move(static_cast<char>('A' + col), 1, symbol);
        game.play(move);
    }

    void buildRisingDiagonal(ConnectFourAbstract& game) {
        put(game, 0, 'X');
        put(game, 1, 'O');
        put(game, 1, 'X');
        put(game, 2, 'O');
        put(game, 2, 'O');
        put(game, 2, 'X');
        put(game, 3, 'O');
        put(game, 3, 'O');
        put(game, 3, 'O');
        put(game, 3, 'X');
    }

    void buildFallingDiagonal(ConnectFourAbstract& game) {
        put(game, 0, 'O');
        put(game, 0, 'O');
        put(game, 0, 'O');
        put(game, 0, 'X');
        put(game, 1, 'O');
        put(game, 1, 'O');
        put(game, 1, 'X');
        put(game, 2, 'O');
        put(game, 2, 'X');
        put(game, 3, 'X');
    }

    void buildComputerRisingDiagonal(ConnectFourAbstract& game) {
        put(game, 0, 'C');
        put(game, 1, 'O');
        put(game, 1, 'C');
        put(game, 2, 'O');
        put(game, 2, 'O');
        put(game, 2, 'C');
        put(game, 3, 'O');
        put(game, 3, 'O');
        put(game, 3, 'O');
    }

    std::string readFile(const std::string& path) {
        std::ifstream file(path.c_str(), std::ios::binary);
        std::string contents((std::istreambuf_iterator<char>(file)),
            std::istreambuf_iterator<char>());
        for (std::string::size_type index = 0;
             (index = contents.find("\r\n", index)) != std::string::npos; ) {
            contents.replace(index, 2, "\n");
            ++index;
        }
        return contents;
    }

    void writeFile(const std::string& path, const std::string& text) {
        std::ofstream file(path.c_str(), std::ios::binary);
        file << text;
        if (!file)
            throw std::runtime_error("Could not write test fixture.");
    }

    void runInteractiveGame(ConnectFourAbstract& game,
        const std::string& inputText, std::string& outputText) {
        std::istringstream scriptedInput(inputText);
        std::ostringstream capturedOutput;
        std::streambuf* previousInput = std::cin.rdbuf(scriptedInput.rdbuf());
        std::streambuf* previousOutput = std::cout.rdbuf(capturedOutput.rdbuf());
        game.playGame();
        std::cin.rdbuf(previousInput);
        std::cout.rdbuf(previousOutput);
        outputText = capturedOutput.str();
    }

    void testCellOperators() {
        Cell cell('B', 3, '.');
        ++cell;
        expect(cell.getState() == 'X', "Prefix increment should cycle empty to X.");
        Cell old = cell++;
        expect(old.getState() == 'X' && cell.getState() == 'O',
            "Postfix increment should return the previous value.");
        --cell;
        expect(cell.getState() == 'X', "Prefix decrement should cycle O to X.");
        old = cell--;
        expect(old.getState() == 'X' && cell.getState() == '.',
            "Postfix decrement should return the previous value.");
        std::ostringstream rendered;
        rendered << cell;
        expect(rendered.str() == ".", "Cell output should print its state.");
        expect(Cell('A', 1, '.') != Cell('B', 1, '.'),
            "Cell equality should include coordinates.");

        Cell extracted;
        std::istringstream validInput("C");
        validInput >> extracted;
        expect(validInput && extracted.getState() == 'C',
            "Cell extraction should accept the computer symbol.");

        std::istringstream invalidInput("#");
        invalidInput >> extracted;
        expect(invalidInput.fail() && extracted.getState() == 'C',
            "Invalid Cell extraction should fail without changing the cell.");
    }

    void testModeWinRules() {
        ConnectFourPlus horizontal(4, 4);
        for (int col = 0; col < 4; ++col)
            put(horizontal, col, 'X');
        expect(horizontal.checkWinner() == 'X',
            "Plus mode should detect a horizontal win at the right boundary.");
        expect(horizontal.isGameEnded(),
            "A winning Plus game should be ended.");

        ConnectFourPlus vertical(4, 4);
        for (int row = 0; row < 4; ++row)
            put(vertical, 0, 'O');
        expect(vertical.checkWinner() == 'O',
            "Plus mode should detect a vertical win at the bottom boundary.");

        ConnectFourPlus computerWin(4, 4);
        for (int col = 0; col < 3; ++col)
            put(computerWin, col, 'C');
        computerWin.computerMove('C', 'X');
        expect(computerWin.checkWinner() == 'C',
            "The computer should take an immediate winning move.");

        ConnectFourPlus blocksHuman(4, 4);
        for (int col = 0; col < 3; ++col)
            put(blocksHuman, col, 'X');
        blocksHuman.computerMove('C', 'X');
        const std::string blockPath = "connect_four_block_test.txt";
        expect(blocksHuman.saveToFile(blockPath),
            "Could not save the computer-blocking test board.");
        expect(readFile(blockPath) == "4 4\n....\n....\n....\nXXXC\n",
            "The computer should block an immediate human win.");
        std::remove(blockPath.c_str());

        ConnectFourPlus ignoresDiagonal(4, 4);
        buildRisingDiagonal(ignoresDiagonal);
        expect(ignoresDiagonal.checkWinner() == 'N',
            "Plus mode should not treat a diagonal as a win.");

        ConnectFourDiag rising(4, 4);
        buildRisingDiagonal(rising);
        expect(rising.checkWinner() == 'X',
            "Diagonal mode should detect a rising diagonal at the board edge.");

        ConnectFourDiag falling(4, 4);
        buildFallingDiagonal(falling);
        expect(falling.checkWinner() == 'X',
            "Diagonal mode should detect a falling diagonal at the board edge.");

        ConnectFourDiag computerDiagonal(4, 4);
        buildComputerRisingDiagonal(computerDiagonal);
        computerDiagonal.computerMove('C', 'X');
        expect(computerDiagonal.checkWinner() == 'C',
            "Diagonal mode should detect the computer's winning diagonal.");

        ConnectFourDiag ignoresHorizontal(4, 4);
        for (int col = 0; col < 4; ++col)
            put(ignoresHorizontal, col, 'C');
        expect(ignoresHorizontal.checkWinner() == 'N',
            "Diagonal mode should not treat a horizontal line as a win.");
    }

    void testInvalidMovesAndFullColumn() {
        ConnectFourPlus game(4, 4);
        put(game, 0, 'X');
        put(game, 0, 'X');
        put(game, 0, 'X');
        put(game, 0, 'X');
        put(game, 0, 'O');

        expect(game.checkWinner() == 'X',
            "A full column should retain its four legal pieces after rejection.");

        put(game, 4, 'X');
        put(game, 0, '#');
        expect(game.checkWinner() == 'X',
            "Out-of-range columns and invalid symbols should not change the winner.");

        const std::string path = "connect_four_invalid_move_test.txt";
        expect(game.saveToFile(path), "Could not save the invalid-move test board.");
        expect(readFile(path) == "4 4\nX...\nX...\nX...\nX...\n",
            "Rejected moves must leave the board unchanged.");
        std::remove(path.c_str());

        bool rejectedDimensions = false;
        try {
            ConnectFourPlus invalid(3, 4);
        }
        catch (const std::invalid_argument&) {
            rejectedDimensions = true;
        }
        expect(rejectedDimensions, "Boards smaller than 4x4 should be rejected.");

        rejectedDimensions = false;
        try {
            ConnectFourPlus tooWide(4, 27);
        }
        catch (const std::invalid_argument&) {
            rejectedDimensions = true;
        }
        expect(rejectedDimensions, "Boards wider than the A-Z interface should be rejected.");

        ConnectFourPlus maximum(ConnectFourAbstract::MAX_ROWS,
            ConnectFourAbstract::MAX_COLUMNS);
        expect(maximum.getHeight() == ConnectFourAbstract::MAX_ROWS &&
            maximum.getWidth() == ConnectFourAbstract::MAX_COLUMNS,
            "The documented maximum board dimensions should be accepted.");
    }

    void testDrawAndCopy() {
        ConnectFourPlus draw(4, 4);
        const int bottomOrder[] = { 0, 1, 2, 3 };
        const char bottomSymbols[] = { 'X', 'O', 'X', 'O' };
        for (int i = 0; i < 4; ++i)
            put(draw, bottomOrder[i], bottomSymbols[i]);

        const int secondOrder[] = { 1, 0, 3, 2 };
        const char secondSymbols[] = { 'X', 'O', 'X', 'O' };
        for (int i = 0; i < 4; ++i)
            put(draw, secondOrder[i], secondSymbols[i]);

        for (int i = 0; i < 4; ++i)
            put(draw, bottomOrder[i], bottomSymbols[i]);
        for (int i = 0; i < 4; ++i)
            put(draw, secondOrder[i], secondSymbols[i]);

        expect(draw.checkWinner() == 'N',
            "The full alternating board should contain no Plus-mode win.");
        expect(draw.isGameEnded(),
            "A full board without a winner should be a draw and end the game.");

        ConnectFourPlus original(4, 4);
        ConnectFourPlus copy(original);
        for (int col = 0; col < 4; ++col)
            put(copy, col, 'X');
        expect(copy.checkWinner() == 'X' && original.checkWinner() == 'N',
            "Copied boards should own independent cell storage.");

        ConnectFourPlus assigned(4, 4);
        assigned = original;
        for (int col = 0; col < 4; ++col)
            put(assigned, col, 'O');
        expect(assigned.checkWinner() == 'O' && original.checkWinner() == 'N',
            "Copy assignment should keep board storage independent.");
    }

    void testSaveLoadAndMalformedFiles() {
        const std::string savePath = "connect_four_save_test.txt";
        const std::string malformedPath = "connect_four_malformed_test.txt";

        ConnectFourPlus source(4, 5);
        put(source, 0, 'C');
        put(source, 1, 'X');
        expect(source.saveToFile(savePath), "Saving a legal board should succeed.");

        ConnectFourDiag loaded;
        expect(loaded.loadFromFile(savePath), "Loading a legal save should succeed.");
        expect(loaded.getHeight() == 4 && loaded.getWidth() == 5,
            "Loading should restore board dimensions.");
        expect(loaded.checkWinner() == 'N',
            "Loading should restore board cells without inventing a winner.");

        writeFile(malformedPath, "4 4\n...X\n....\n....\n....\n");
        expect(!loaded.loadFromFile(malformedPath),
            "Loading a floating piece should fail.");
        expect(loaded.getHeight() == 4 && loaded.getWidth() == 5,
            "A failed load should leave the current board dimensions unchanged.");

        writeFile(malformedPath, "4 4\n....\n....\n....\n...*\n");
        expect(!loaded.loadFromFile(malformedPath),
            "Loading an unsupported cell symbol should fail.");
        expect(loaded.getWidth() == 5,
            "A malformed load should not partially replace the current board.");

        std::remove(savePath.c_str());
        std::remove(malformedPath.c_str());
    }

    void testUndo() {
        const std::string emptySave = "connect_four_empty_test.txt";
        writeFile(emptySave, "4 4\n....\n....\n....\n....\n");

        ConnectFourPlusUndo game(4, 4);
        put(game, 0, 'X');
        game.computerMove('C', 'X');
        expect(game.undo() == 'C',
            "Undo should return the most recent computer symbol.");
        expect(game.undo() == 'X',
            "Undo should then restore the human move in PvC order.");

        put(game, 1, 'X');
        expect(game.loadFromFile(emptySave),
            "Loading into PlusUndo should succeed.");
        expect(game.undo() == '\0',
            "Loading a board should clear stale undo history.");

        ConnectFourPlusUndo copied(4, 4);
        put(copied, 2, 'O');
        ConnectFourPlusUndo copy(copied);
        ConnectFourPlusUndo assigned(4, 4);
        assigned = copied;
        expect(copy.undo() == 'O' && assigned.undo() == 'O' &&
            copied.undo() == 'O',
            "Copied undo histories should be independent.");

        std::remove(emptySave.c_str());
    }

    void testInteractiveUndoAndTurnRestoration() {
        const std::string pvpSave = "connect_four_pvp_undo_test.txt";
        const std::string pvcSave = "connect_four_pvc_undo_test.txt";
        const std::string loadFixture = "connect_four_turn_load_test.txt";
        const std::string failedLoad = "connect_four_missing_turn_test.txt";

        ConnectFourPlusUndo pvp(4, 4);
        std::string pvpOutput;
        runInteractiveGame(pvp, "N\n1\nA\nB\nUNDO\nQ\n", pvpOutput);
        const std::string::size_type pvpUndo = pvpOutput.find("Undo:");
        expect(pvpUndo != std::string::npos &&
            pvpOutput.find("Player 2 (O) turn.", pvpUndo) != std::string::npos,
            "PvP undo should remove O's move and return the turn to O.");
        expect(pvp.saveToFile(pvpSave), "Could not save the PvP undo board.");
        expect(readFile(pvpSave) == "4 4\n....\n....\n....\nX...\n",
            "PvP undo should leave the earlier X move on the board.");
        std::remove(pvpSave.c_str());

        ConnectFourPlusUndo pvc(4, 4);
        std::string pvcOutput;
        runInteractiveGame(pvc, "N\n2\nA\nUNDO\nQ\n", pvcOutput);
        const std::string::size_type pvcUndo =
            pvcOutput.find("Human and computer moves undone.");
        expect(pvcUndo != std::string::npos &&
            pvcOutput.find("Player 1 (X) turn.", pvcUndo) != std::string::npos,
            "PvC undo should remove both moves and restore the human turn.");
        expect(pvc.saveToFile(pvcSave), "Could not save the PvC undo board.");
        expect(readFile(pvcSave) == "4 4\n....\n....\n....\n....\n",
            "PvC undo should remove both the computer and human pieces.");
        std::remove(pvcSave.c_str());

        writeFile(loadFixture, "4 4\n....\n....\n....\n....\n");
        ConnectFourPlusUndo loaded(4, 4);
        std::string loadOutput;
        runInteractiveGame(loaded, "N\n1\nA\nB\nLOAD " + loadFixture + "\nQ\n",
            loadOutput);
        const std::string::size_type loadPosition =
            loadOutput.find("Game successfully loaded");
        expect(loadPosition != std::string::npos &&
            loadOutput.find("Player 1 (X) turn.", loadPosition) != std::string::npos,
            "A successful load should restore X as the next player.");
        std::remove(loadFixture.c_str());

        std::remove(failedLoad.c_str());
        ConnectFourPlusUndo notLoaded(4, 4);
        std::string failedLoadOutput;
        runInteractiveGame(notLoaded, "N\n1\nA\nLOAD " + failedLoad + "\nQ\n",
            failedLoadOutput);
        const std::string::size_type firstO =
            failedLoadOutput.find("Player 2 (O) turn.");
        expect(firstO != std::string::npos &&
            failedLoadOutput.find("Player 2 (O) turn.", firstO + 1) != std::string::npos,
            "A failed load should preserve the current player's turn.");
        const std::string failedLoadBoard = "connect_four_failed_load_test.txt";
        expect(notLoaded.saveToFile(failedLoadBoard),
            "Could not save after the failed-load test.");
        expect(readFile(failedLoadBoard) == "4 4\n....\n....\n....\nX...\n",
            "A failed load should leave the current board unchanged.");
        std::remove(failedLoadBoard.c_str());
    }

    void testMalformedInputAndFailedFileOperations() {
        ConnectFourPlus game(4, 4);
        std::string output;
        runInteractiveGame(game, "N\nnot-a-number\n1\n?\nA\nQ\n", output);
        expect(output.find("Invalid choice. Enter 1 or 2.") != std::string::npos,
            "Malformed match-type input should be rejected and recover.");
        expect(output.find("Invalid command.") != std::string::npos,
            "Malformed move input should be rejected without losing the turn.");

        const std::string savedBoard = "connect_four_input_recovery_test.txt";
        expect(game.saveToFile(savedBoard), "Could not save the input recovery board.");
        expect(readFile(savedBoard) == "4 4\n....\n....\n....\nX...\n",
            "The valid move after malformed input should be applied to X's turn.");
        std::remove(savedBoard.c_str());

        const std::string missingSave = "connect_four_missing_file_test.txt";
        std::remove(missingSave.c_str());
        expect(!game.loadFromFile(missingSave),
            "Loading a missing file should report failure.");
        expect(!game.saveToFile("."),
            "Saving to a directory should report a file-operation failure.");
    }

}

int main() {
    std::ostringstream capturedOutput;
    std::ostringstream capturedErrors;
    std::streambuf* originalOutput = std::cout.rdbuf(capturedOutput.rdbuf());
    std::streambuf* originalErrors = std::cerr.rdbuf(capturedErrors.rdbuf());

    try {
        testCellOperators();
        testModeWinRules();
        testInvalidMovesAndFullColumn();
        testDrawAndCopy();
        testSaveLoadAndMalformedFiles();
        testUndo();
        testInteractiveUndoAndTurnRestoration();
        testMalformedInputAndFailedFileOperations();

        std::cout.rdbuf(originalOutput);
        std::cerr.rdbuf(originalErrors);
        std::cout << "Passed " << checks << " checks.\n";
        return 0;
    }
    catch (const std::exception& error) {
        std::cout.rdbuf(originalOutput);
        std::cerr.rdbuf(originalErrors);
        std::cerr << "Test failure after " << checks
            << " checks: " << error.what() << "\n";
        return 1;
    }
}
