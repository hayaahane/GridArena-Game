# GridArena – Board Games Collection

## About the Project
GridArena is a C++ board games application that provides a graphical interface for playing multiple board games. The project is built using Object-Oriented Programming (OOP) concepts and the provided Board Game Framework.

Players can select a game, choose their player types, and play through a Windows graphical interface.

## Features
- Graphical User Interface (GUI) built using the Windows API.
- Multiple board games available in one application.
- Support for Human, Random Computer, and Smart AI players.
- Option to choose the player type for each player.
- Automatic AI moves during gameplay.
- Game status messages to show whose turn it is and announce the result.
- Interactive board cells for selecting and submitting moves.

## Available Games
The application includes the following games:

1. Numerical Tic-Tac-Toe
2. Infinity Tic-Tac-Toe
3. Memory Tic-Tac-Toe
4. SUS
5. Four in a Row
6. Misère Tic-Tac-Toe
7. Diamond Tic-Tac-Toe
8. 5×5 Tic-Tac-Toe
9. Word Tic-Tac-Toe
10. Pyramid Tic-Tac-Toe
11. 4×4 Tic-Tac-Toe

## Player Types
- **Human:** The player makes moves manually using the GUI.
- **Random Computer:** The computer selects a random valid move.
- **Smart AI:** The computer uses the game's AI strategy to choose a move.

Each player can have a different player type.

## Technologies Used
- C++
- Object-Oriented Programming (OOP)
- Windows API (Win32)
- Board Game Framework
- Visual Studio Code
- MinGW / GCC (for compilation, if configured)

## Project Structure
- `GridArenaGUI.cpp` – Contains the graphical interface, window handling, board drawing, and user interaction.
- `BoardGame_Framework.h` – Provides the common framework classes and game interfaces.
- Game header (`.h`) and source (`.cpp`) files – Contain the implementation of each individual game.

## How to Run
1. Clone or download the repository.
2. Open the project folder in Visual Studio Code.
3. Make sure a C++ compiler is installed and configured.
4. Compile the GUI source file together with the required game implementation files.
5. Run the generated executable.

**Note:** The project uses the Windows API, so it is intended to run on Windows.

## How to Play
1. Launch GridArena.
2. Select a game from the main menu.
3. Choose the player type for each player.
4. Start the game.
5. Make moves by interacting with the board.
6. Follow the status message to know the current turn and the game result.

## Project Goal
The goal of this project is to apply OOP concepts, reuse a common board game framework, and integrate different game implementations into one interactive graphical application.
