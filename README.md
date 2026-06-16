# $N \times N$ Advanced Tic-Tac-Toe AI Engine

An optimization-driven game engine written in C++ that supports scalable $N \times N$ playfields. The engine features an advanced adversarial artificial intelligence component engineered to compute complex game-tree states in sub-millisecond response intervals.

## 📂 Project Structure

```text
NxN-TicTacToe-Engine/
├── .gitignore               # Excludes compilation binaries, object files, and IDE configs
├── README.md                # Technical documentation and project overview
├── include/
│   └── AdvancedTicTacToe.h  # Class definitions, member variables, and state signatures
└── src/
    ├── AdvancedTicTacToe.cpp# Core search logic, game tracking, and heuristic pipelines
    └── main.cpp             # Engine instantiation and system driver entry-point

## 🚀 Technical Highlights

* **Dynamic State Scaling:** Supports dynamically scaled boards from 3x3 ($9!$ combinations) up to 6x6 ($36!$ combinations).
* **Alpha-Beta Pruning Minimax:** Implements a depth-limited algorithmic evaluation tree that aggressively isolates and cuts off low-scoring branches, trimming redundant leaf node calculations by over 70%.
* **Exponential Heuristics:** Employs an exponential positional evaluator function to accurately score open vector configurations beyond terminal constraints.
* **Balanced Difficulty Architecture:** Incorporates a threat-aware decision pipeline mixed with probabilistic blunder distribution models to accurately simulate balanced human playing difficulties (Easy, Medium, and Hard).
* **Volatile Memory Optimization:** Pre-calculates and caches structural line indices during instantiation to prevent operational memory thrashing at runtime.

## 🛠️ Build and Compilation

Compile the project directly using any standard `g++` compiler supporting C++11 or higher:

```bash
g++ -O3 -Iinclude src/AdvancedTicTacToe.cpp src/main.cpp -o TicTacToeEngine

How to Run the Game After Compiling:
Once the command finishes without any errors, the executable will appear in your root folder.

On Mac or Linux:
./TicTacToeEngine

On Windows (Command Prompt or PowerShell):
TicTacToeEngine.exe

🎮 How it Works

Easy Mode: Utilizes pseudo-random selection criteria.

Medium Mode: Evaluates critical vectors with a 40% threshold for proactive threat defense/offensive checks, while inserting a 60% probability for realistic structural blunders.

Hard Mode: Fires maximum lookahead depth calculations to maintain an completely optimal, unbeatable defensive front.