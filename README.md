# Connect Four (C++)

A cleaned and tested version of the Connect Four homework project. It keeps the original class-based design and command-line interface while improving move validation, game-state handling, file loading, undo behavior, and memory safety.

## Game modes

- **ConnectFourPlus** — horizontal and vertical four-in-a-row.
- **ConnectFourDiag** — diagonal four-in-a-row in either direction.
- **ConnectFourPlusUndo** — horizontal and vertical four-in-a-row, with undo.
- Each mode supports player-versus-player and player-versus-computer games.

The computer first takes a winning move when available, then blocks an immediate human win. Otherwise it chooses a random legal column. The computer uses C; the human uses X; the second human uses O.

## Requirements

- A C++11-compatible compiler.
- Windows instructions below use either MinGW-w64 g++ or Microsoft Visual C++ cl.
- CMake 3.10 or newer is optional. A CMake build definition is included, but it has not been verified because CMake was unavailable in the review environment.

Boards have 4–1000 rows and 4–26 columns. Columns are entered as letters A–Z.

## Build and run on Windows

From the repository root, using MinGW-w64:

~~~powershell
g++ -std=c++11 -Wall -Wextra -Wpedantic .\src\main.cpp .\src\Cell.cpp .\src\ConnectFourAbstract.cpp .\src\ConnectFourPlus.cpp .\src\ConnectFourDiag.cpp .\src\ConnectFourPlusUndo.cpp -o ConnectFour.exe
.\ConnectFour.exe
~~~

Using Microsoft Visual C++ from a Developer PowerShell (command provided, not tested in the review environment):

~~~powershell
cl /nologo /std:c++14 /EHsc /W4 /permissive- /I src src\main.cpp src\Cell.cpp src\ConnectFourAbstract.cpp src\ConnectFourPlus.cpp src\ConnectFourDiag.cpp src\ConnectFourPlusUndo.cpp /Fe:ConnectFour.exe
.\ConnectFour.exe
~~~

C++14 is selected for broad MSVC compatibility; the project itself uses C++11 features.

CMake build (configuration provided, not verified here) with MinGW Makefiles:

~~~powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
.\build\connect_four.exe
ctest --test-dir build --output-on-failure
~~~

With Visual Studio's CMake generator, omit -G "MinGW Makefiles" and run the executable under build\Debug or build\Release, depending on the selected configuration.

## How to play

Choose a game mode from the main menu. At the board-size prompt, enter N to use the default 5x5 board, or Y and then enter a height and width. Choose player-versus-player or player-versus-computer.

During a human turn, enter a column letter or one of these commands:

- SAVE filename — save the board.
- LOAD filename — load a board.
- UNDO — undo the last move in PlusUndo mode. In computer mode, it removes the computer move and the preceding human move when both are available.
- Q — quit the current game.

The CLI ends as soon as a win or draw is detected, so it does not offer an undo prompt after a terminal move.

Invalid columns, full columns, invalid symbols, and malformed save files are rejected.

## Save file format and limitations

A save file contains the row and column counts followed by one row of cells per line. Legal cells are ., X, O, and C. Rows must have the declared width, and pieces must be supported by pieces below them.

The existing format stores the board only. It does not store the selected mode, next player, or undo history. After a successful load, play resumes with X; undo history is cleared. The computer uses a simple immediate-win/block strategy with random legal moves otherwise.

The original interface declares both play() and play(const Cell&), but no assignment specification or CLI call site in the supplied project defines the no-argument method's intended contract. The current implementation treats play() as one computer move; this is an inference. The CLI uses computerMove() for AI turns and play(const Cell&) for human moves. Until the assignment contract is confirmed, prefer those explicit entry points and do not treat the no-argument wrapper as a documented requirement.

src/board1.txt and src/board2.txt are retained legacy board sketches. They do not use the save-file format and are not loaded by the game.

## Tests

The dependency-free test executable checks Cell operators, mode-specific win rules, computer wins, invalid moves, board boundaries, draw detection, copying, save/load validation, and undo history.

Run with CMake:

~~~powershell
ctest --test-dir build --output-on-failure
~~~

Or compile the tests directly with MinGW-w64:

~~~powershell
g++ -std=c++11 -Wall -Wextra -Wpedantic -I .\src .\tests\GameTests.cpp .\src\Cell.cpp .\src\ConnectFourAbstract.cpp .\src\ConnectFourPlus.cpp .\src\ConnectFourDiag.cpp .\src\ConnectFourPlusUndo.cpp -o ConnectFourTests.exe
.\ConnectFourTests.exe
~~~

## Academic attribution

This repository starts from the Connect Four OOP HW4 coursework supplied under the name Yusuf Çınar (student number 230104004058). The work here improves and documents that starting project; it does not present the original homework as entirely new work.
