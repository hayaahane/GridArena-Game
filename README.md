# GridArena-Game
GridArena: A modular C++ collection of Tic-Tac-Toe variants built with OOP principles, templates and smart AI players (CS213 - FCAI CU).
# 🎮 GridArena — Board Games Collection

<p align="center">
  **One Framework. Multiple Games. Endless Challenges.**
</p>

A C++ board games collection built using Object-Oriented Programming and a reusable Board Game Framework. GridArena brings together 11 different board games in one application through a unified menu, multiple player modes, and a modular architecture.

---

## ✨ Project Overview

GridArena demonstrates how a shared framework can support different board games while keeping each game's rules and behavior independent.

The project focuses on:
- Object-Oriented Programming principles.
- Reusable and extensible architecture.
- Separation of game logic, player behavior, and user interaction.
- Human, Random, and Smart AI player modes where supported.
- A unified menu to access all available games.

## 🕹️ Games Collection

The application includes **11 games**, divided into eight individual games and three group games.

### 👤 Individual Games

| # | Game | Description |
|---|------|-------------|
| 1 | SUS | A strategy game based on forming the sequence SUS. |
| 2 | Four-in-a-Row | Players compete to connect four symbols in a row. |
| 3 | 5×5 Tic-Tac-Toe | A larger Tic-Tac-Toe board with a sequence-counting winning condition. |
| 4 | Word Tic-Tac-Toe | Players place letters to form valid dictionary words. |
| 5 | Misère Tic-Tac-Toe | A variation with a different winning condition from classic Tic-Tac-Toe. |
| 6 | Diamond Tic-Tac-Toe | A Tic-Tac-Toe variation played on a diamond-shaped board. |
| 7 | 4×4 Tic-Tac-Toe | A Tic-Tac-Toe variation played on a 4×4 board. |
| 8 | Pyramid Tic-Tac-Toe | A variation played on a pyramid-shaped board. |

### 👥 Group Games

| # | Game | Description |
|---|------|-------------|
| 9 | Numerical Tic-Tac-Toe | Players use numbers instead of traditional X and O symbols. |
| 10 | Infinity Tic-Tac-Toe | An evolving 3×3 game where the oldest moves disappear. |
| 11 | Memory Tic-Tac-Toe | A memory-based variation of Tic-Tac-Toe. |

## Player Modes

Depending on the game implementation, players can choose from:

- **Human Player:** Makes moves manually.
- **Random Computer:** Selects from available valid moves.
- **Smart AI:** Uses game-specific decision-making to select moves.

## 🏗️ Project Structure

```text
GridArena-Game/
│
├── BoardGame_Framework.h
├── main.cpp
│
├── SUS.cpp
├── SUS.h
├── FourInARow.cpp
├── FourInARow.h
│
├── 5x5TicTacToe.cpp
├── 5x5Tic-Tac-Toe.h
├── WordTicTacToe.cpp
├── WordTicTacToe.h
├── dic.txt
│
├── MisereTicTacToe.cpp
├── MisereTicTacToe.h
├── DiamondTicTacToe.cpp
├── DiamondTicTacToe.h
│
├── NumericalTicTacToe.cpp
├── NumericalTicTacToe.h
├── InfinityTicTacToe.cpp
├── InfinityTicTacToe.h
├── MemoryTicTacToe.cpp
├── MemoryTicTacToe.h
│
├── FourByFourTicTacToe.cpp
├── FourByFourTicTacToe.h
├── PyramidTicTacToe.cpp
├── PyramidTicTacToe.h
│
└── README.md
```

## Technologies Used

- **Programming Language:** C++
- **C++ Standard:** C++17
- **Compiler:** GCC (MSYS2 UCRT64)
- **Development Environment:** Visual Studio Code
- **Version Control:** Git & GitHub

##  Object-Oriented Programming

The project demonstrates the four fundamental OOP principles:

| Principle | Application |
|---|---|
| Encapsulation | Organizing data and related operations within classes. |
| Inheritance | Extending shared framework classes to implement specific games. |
| Polymorphism | Using common base-class interfaces for different game implementations. |
| Abstraction | Defining shared interfaces while leaving game-specific behavior to derived classes. |

##  Project Goals

- Build a reusable framework for multiple board games.
- Apply OOP concepts in a practical C++ project.
- Keep game rules modular and independent.
- Support different player types and AI strategies.
- Integrate all games into one application.

---

<p align="center">
  **GRIDARENA**
  <br>
  *One Framework. Multiple Games. Endless Challenges.*
</p>
