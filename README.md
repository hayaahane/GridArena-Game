
# 🎮 GridArena — Board Games Collection

<p align="center">
  <strong>One Framework. Multiple Games. Endless Challenges.</strong>
</p>

A modular C++ collection of **11 Tic-Tac-Toe variants** built with Object-Oriented Programming principles, C++ templates, and Smart AI players (CS213 — Faculty of Computers and Artificial Intelligence, Cairo University).

Built on top of the unmodified `BoardGame_Framework.h` (Open/Closed Principle), GridArena runs the exact same game logic and AI players in **both a Console (CLI) application and a native Windows Graphical User Interface (Win32 GUI)**.

---

## Project Overview

GridArena demonstrates how a single reusable framework can power diverse board games while keeping each game's rules independent.

Key highlights:
- **Strict Open/Closed Principle:** Zero modifications to `BoardGame_Framework.h`.
- **Clean Architecture:** Complete separation of game logic (`Board<T>`), player decisions (`Player<T>`), presentation (`UI<T>` / Win32 GUI), and turn control (`GameEngine<T>`).
- **Multiple Modes:** Human vs. Human, Human vs. Random Computer, and Human vs. Smart AI (Minimax / Negamax with Alpha-Beta Pruning on all 8 individual games).
- **Dual Interface:** Unified Console Menu (`main.cpp`) and interactive Win32 GUI (`GridArenaGUIx.cpp`).

---

## Games Collection

The application includes **11 games**, divided into eight individual games (with Smart AI) and three group games.

### Individual Games (with Smart AI)

| # | Game | Description |
| - | --- | --- |
| 1 | **SUS** | 3×3 grid where players place `S` or `U` to form the most `S-U-S` sequences. |
| 2 | **Four-in-a-Row** | 6×7 gravity-based Connect Four grid; align four marks in any direction. |
| 3 | **5×5 Tic-Tac-Toe** | 5×5 board played for 24 moves; the player with the most 3-in-a-row sequences wins. |
| 4 | **Word Tic-Tac-Toe** | 3×3 grid where players place letters (`A–Z`) to form valid 3-letter words from `dic.txt`. |
| 5 | **Misère Tic-Tac-Toe** | Inverse 3×3 Tic-Tac-Toe where forming 3-in-a-row loses the game. |
| 6 | **Diamond Tic-Tac-Toe** | 7×7 diamond-shaped grid; win by completing a line of 3 and a line of 4 in different directions. |
| 7 | **4×4 Tic-Tac-Toe** | Piece-sliding 4×4 board where players slide tokens orthogonally to align 3-in-a-row. |
| 8 | **Pyramid Tic-Tac-Toe** | 9-cell pyramid grid (1-3-5 layout) with classic 3-in-a-row win rules. |

### Group Games

| # | Game | Description |
| - | --- | --- |
| 9 | **Numerical Tic-Tac-Toe** | 3×3 grid using odd (`1,3,5,7,9`) and even (`2,4,6,8`) numbers to make a line sum to `15`. |
| 10 | **Infinity Tic-Tac-Toe** | 3×3 grid where the oldest mark vanishes after the 6th move, keeping at most 3 marks per player. |
| 11 | **Memory Tic-Tac-Toe** | 3×3 grid where placed marks are hidden as `?` until the game ends. |

---

## Player Modes

| Player Type | Description |
| --- | --- |
| **Human Player** | Makes moves manually via the GUI or Console. |
| **Random Computer** | Selects randomly from available valid moves. |
| **Smart AI** | Uses game-specific Minimax / Negamax search (with Alpha-Beta Pruning) to choose strong or optimal moves. |

---

## How to Build & Run

> **Important:** Make sure `dic.txt` is in the same directory as the compiled executable so **Word Tic-Tac-Toe** can load its dictionary. Never compile `main.cpp` and `GridArenaGUIx.cpp` together in the same build.

### Option 1: Run the Windows GUI (`GridArenaGUIx.cpp`) — Recommended

#### Using GCC / MinGW-w64 (MSYS2 / PowerShell)
Run the following commands from the project root directory:

```powershell
g++ -std=c++17 GridArenaGUIx.cpp NumericalTicTacToe.cpp InfinityTicTacToe.cpp MemoryTicTacToe.cpp SUS.cpp FourInARow.cpp MisereTicTacToe.cpp DiamondTicTacToe.cpp "Tic-Tac-Toe(5x5).cpp" "Word Tic-tac-toe.cpp" PyramidTic-Tac-Toe.cpp "Tic-Tac-Toe(4x4).cpp" -o GridArenaGUIx.exe -mwindows -lgdi32
.\GridArenaGUIx.exe
```

#### Using Visual Studio (Windows Desktop Application)
1. Create a **Windows Desktop Application** (or Empty C++ Project with Subsystem set to **Windows `/SUBSYSTEM:WINDOWS`**).
2. Add `BoardGame_Framework.h`, `GridArenaGUIx.cpp`, and all 11 game `.h` / `.cpp` files (**exclude `main.cpp`**).
3. Place `dic.txt` in the project working directory.
4. Build and run (`Ctrl + F5`).

#### GUI Controls
- **Navigation:** Click any game card from the main menu, choose an opponent mode (`Human vs Human`, `Human vs Random AI`, or `Human vs Smart AI`), and use the bottom bar to switch modes, restart (`NEW GAME`), or return (`BACK`).
- **Standard Placement Games:** Click any empty cell to place your mark.
- **Word Tic-Tac-Toe:** Press a letter key (`A–Z`) on your keyboard, then click an empty cell.
- **Numerical Tic-Tac-Toe:** Press a number key (`1–9`) on your keyboard, then click an empty cell.
- **4×4 Tic-Tac-Toe:** Click one of your pieces first, then click an adjacent empty cell to slide it.

---

### Option 2: Run the Console Version (`main.cpp`)

#### Using GCC / MinGW-w64 (MSYS2 / PowerShell)
```powershell
g++ -std=c++17 main.cpp NumericalTicTacToe.cpp InfinityTicTacToe.cpp MemoryTicTacToe.cpp SUS.cpp FourInARow.cpp MisereTicTacToe.cpp DiamondTicTacToe.cpp "Tic-Tac-Toe(5x5).cpp" "Word Tic-tac-toe.cpp" PyramidTic-Tac-Toe.cpp "Tic-Tac-Toe(4x4).cpp" -o GridArenaConsole.exe
.\GridArenaConsole.exe
```

#### Using Visual Studio (Console App)
1. Create a **Console App** project.
2. Add `BoardGame_Framework.h`, `main.cpp`, and all 11 game `.h` / `.cpp` files (**exclude `GridArenaGUIx.cpp`**).
3. Place `dic.txt` in the project working directory, then build and run.

---

## Project Structure

```text
GridArena-Game/
│
├── BoardGame_Framework.h
├── main.cpp
├── GridArenaGUIx.cpp
├── dic.txt
│
├── SUS.h
├── SUS.cpp
├── FourInARow.h
├── FourInARow.cpp
│
├── Tic-Tac-Toe(5x5).h
├── Tic-Tac-Toe(5x5).cpp
├── Word Tic-tac-toe.h
├── Word Tic-tac-toe.cpp
│
├── MisereTicTacToe.h
├── MisereTicTacToe.cpp
├── DiamondTicTacToe.h
├── DiamondTicTacToe.cpp
│
├── Tic-Tac-Toe(4x4).h
├── Tic-Tac-Toe(4x4).cpp
├── PyramidTic-Tac-Toe.h
├── PyramidTic-Tac-Toe.cpp
│
├── NumericalTicTacToe.h
├── NumericalTicTacToe.cpp
├── InfinityTicTacToe.h
├── InfinityTicTacToe.cpp
├── MemoryTicTacToe.h
├── MemoryTicTacToe.cpp
│
├── TEAM.txt
└── README.md
```

---

## Technologies Used

| Category | Technology |
| --- | --- |
| **Language** | C++ (C++17) |
| **Compiler** | GCC (MSYS2 MinGW64 / UCRT64) & MSVC (Visual Studio) |
| **GUI** | Windows API (Win32 / GDI32) |
| **IDE** | Visual Studio Code / Visual Studio |
| **Version Control** | Git & GitHub |

---

## Object-Oriented Programming (APIE)

| Principle | Application in GridArena |
| --- | --- |
| **Abstraction** | Shared base interfaces (`Board<T>`, `Player<T>`, `UI<T>`) define clear contracts independent of game rules. |
| **Polymorphism** | `GameEngine<T>` operates on any game board, UI, and player type through base-class smart pointers. |
| **Inheritance** | Every game extends the framework classes without modifying `BoardGame_Framework.h`. |
| **Encapsulation** | Grid states, move histories
&#x20; \*\*GRIDARENA\*\*
&#x20; \<br>
&#x20; \*One Framework. Multiple Games. Endless Challenges.\*
\</p>
