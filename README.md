# 🎮 FCAI Board Games (CS213 Assignment 3)

Hey there! 👋 Welcome to our **FCAI Board Games** repository!

This is an object-oriented C++ board game suite built for **CS213 Assignment 3 (Part 2)**. Designed around a reusable, extensible framework (`BoardGame_Framework.h` / `namespace bgf`), the project cleanly decouples game rules, player logic, rendering, and turn control—allowing **12 distinct Tic-Tac-Toe variants and board games** to run seamlessly on top of the exact same core engine.

Whether you're playing classic 3×3 X-O, testing dictionary-validated Word Tic-Tac-Toe, or exploring the Win32 GUI integration, everything follows the **Open/Closed Principle** without modifying the core framework classes.

---

## 🛠️ System Architecture & Features

The project is built around a modular architecture inside `namespace bgf` that separates game logic, player strategies, and user interfaces:

* **Core Framework (`BoardGame_Framework.h`):**
  * `Move<T>`: Encapsulates target coordinates, symbol `T`, and an optional origin pair (`std::optional<std::pair<int, int>>`) for movement-based games.
  * `Board<T>` *(Abstract)*: Manages the 2D grid and move counter, requiring `update_board()`, `is_win()`, and `is_draw()`, plus optional hooks (`is_lose()`, `undo_move()`, `clone()`, `get_valid_moves()`, `get_display_matrix()`).
  * `Player<T>` & `RandomPlayer<T>`: Holds player identity, `PlayerType` (`HUMAN`, `RANDOM`, `AI`), and a read-only `const Board<T>*`; `RandomPlayer<T>` selects valid moves automatically.
  * `UI<T>`, `ConsoleUI<T>` & `GameEngine<T>`: Decouples all console/GUI I/O from game logic (keeping board and AI classes free of direct `std::cin` / `std::cout`), while `GameEngine<T>` manages turn loops and win/lose/draw states via `std::shared_ptr`.
* **Open/Closed Extension:**
  * Every game subclasses `Board<T>` (and pairs with its own `ConsoleUI<T>` subclass) without modifying `BoardGame_Framework.h` or `GameEngine<T>`.
* **Console & Windows GUI Support:**
  * **Console (`main.cpp`):** Wires each game's board, UI, and players into `GameEngine<T>` and runs a blocking terminal loop via `game.run()`.
  * **Windows GUI (`XO-Windows.cpp` / `TicTacToeGui`):** Reuses the core board and `GameEngine<T>` classes non-blockingly through Win32 events calling `submit_move()` and `step_ai()`.

---

## 🎲 Supported Games (12 Integrated Games)

All games are launched interactively from the main menu in `main.cpp`:

| Menu # | Game Name | Source Files | Highlights / Rules |
| :---: | :--- | :--- | :--- |
| **1** | Classic X-O (3×3) | `XO_Game.h` / `.cpp` | Standard 3×3 Tic-Tac-Toe (`XOBoard`, `XOMinimaxPlayer`, `XOConsoleUI`). |
| **2** | Numerical Tic-Tac-Toe | `Numerical_Game.h` / `.cpp` | Uses `GameEngine<int>` — players place numbers to sum to 15. |
| **3** | Memory Tic-Tac-Toe | `Memory_Game.h` / `.cpp` | Group game where placed marks are hidden on display. |
| **4** | 5×5 Tic-Tac-Toe | `FiveByFive_Game.h` / `.cpp` | 24-move game scored by total 3-in-a-row sequences (rows, columns, diagonals). |
| **5** | SUS | `SUS_Game.h` / `.cpp` | Players place `S` and `U` on a 3×3 grid to form `S-U-S` sequences. |
| **6** | Misère Tic-Tac-Toe (#5) | `Misere_Game.h` / `.cpp` | Inverse Tic-Tac-Toe where completing 3-in-a-row loses. |
| **7** | Diamond Tic-Tac-Toe (#6) | `Diamond_Game.h` / `.cpp` | Diamond-shaped board layout with custom win conditions. |
| **8** | 4×4 Tic-Tac-Toe (#7) | `FourByFour_Game.h` / `.cpp` | 4×4 board variant extending `Board<char>`. |
| **9** | Pyramid Tic-Tac-Toe (#8) | `Pyramid_Game.h` / `.cpp` | Pyramid-shaped grid layout and specialized move validation. |
| **10** | Connect Four | `ConnectFour_Game.h` / `.cpp` | Column-drop gravity mechanics on a 7-column board. |
| **11** | Word Tic-Tac-Toe | `WordTTT_Game.h` / `.cpp` | Players place letters (`A–Z`) validated against `dic.txt`. |
| **12** | Infinity Tic-Tac-Toe | `Infinity_Game.h` / `.cpp` | Group game where older moves vanish as new turns are played. |

---

## ⚙️ Building & Running

### Requirements
* Modern C++ compiler supporting **C++17** or later (`g++`, `clang++`, or MSVC).
* Standard C++ libraries (`<iostream>`, `<string>`, `<array>`, `<memory>`, `<optional>`).
* Keep `dic.txt` in the same working directory as the executable when running **Word Tic-Tac-Toe**.

### Quick Start

1. **Clone the repository:**
   ```bash
   git clone <YOUR-REPO-URL>
   cd CS213_Part2
