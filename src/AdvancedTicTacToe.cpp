#include "AdvancedTicTacToe.hpp"
#include <iostream>
#include <algorithm>
#include <chrono>
#include <cmath>

AdvancedTicTacToe::AdvancedTicTacToe() : N(3), maxDepth(9), currentDifficulty(Difficulty::HARD) {
    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    rng = std::mt19937(seed);
}

void AdvancedTicTacToe::precalculateWinningLines() {
    winningLines.clear();
    for (int i = 0; i < N; ++i) {
        std::vector<int> row;
        for (int j = 0; j < N; ++j) row.push_back(i * N + j);
        winningLines.push_back(row);
    }
    for (int j = 0; j < N; ++j) {
        std::vector<int> col;
        for (int i = 0; i < N; ++i) col.push_back(i * N + j);
        winningLines.push_back(col);
    }
    std::vector<int> diag1;
    for (int i = 0; i < N; ++i) diag1.push_back(i * N + i);
    winningLines.push_back(diag1);

    std::vector<int> diag2;
    for (int i = 0; i < N; ++i) diag2.push_back(i * N + (N - 1 - i));
    winningLines.push_back(diag2);
}

void AdvancedTicTacToe::printBoard() const {
    std::cout << "\n";
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            int pos = i * N + j;
            if (board[pos] == HUMAN) {
                std::cout << " " << RED << HUMAN << RESET << " ";
            } else if (board[pos] == AI) {
                std::cout << " " << BLUE << AI << RESET << " ";
            } else {
                if (pos + 1 < 10) std::cout << " " << (pos + 1) << " ";
                else std::cout << " " << (pos + 1) << "";
            }
            if (j < N - 1) std::cout << "|";
        }
        std::cout << "\n";
        if (i < N - 1) {
            for (int k = 0; k < N; ++k) {
                std::cout << "---";
                if (k < N - 1) std::cout << "+";
            }
            std::cout << "\n";
        }
    }
    std::cout << "\n";
}

bool AdvancedTicTacToe::isMovesLeft() const {
    return std::any_of(board.begin(), board.end(), [this](char c) { return c == EMPTY; });
}

int AdvancedTicTacToe::evaluateBoard(bool& isTerminal) const {
    int totalScore = 0;
    isTerminal = false;

    for (const auto& line : winningLines) {
        int aiCount = 0;
        int humanCount = 0;

        for (int idx : line) {
            if (board[idx] == AI) aiCount++;
            else if (board[idx] == HUMAN) humanCount++;
        }

        if (aiCount == N) {
            isTerminal = true;
            return 1000000; 
        }
        if (humanCount == N) {
            isTerminal = true;
            return -1000000;
        }

        if (aiCount > 0 && humanCount == 0) {
            totalScore += std::pow(10, aiCount - 1);
        } else if (humanCount > 0 && aiCount == 0) {
            totalScore -= std::pow(10, humanCount - 1); 
        }
    }
    return totalScore;
}

int AdvancedTicTacToe::minimax(int depth, bool isMax, int alpha, int beta) {
    bool isTerminal = false;
    int score = evaluateBoard(isTerminal);

    if (isTerminal) {
        return (score > 0) ? (score - depth) : (score + depth);
    }
    if (!isMovesLeft()) return 0;
    if (depth >= maxDepth) return score; 

    if (isMax) {
        int best = -10000000;
        for (int i = 0; i < N * N; ++i) {
            if (board[i] == EMPTY) {
                board[i] = AI;
                best = std::max(best, minimax(depth + 1, false, alpha, beta));
                board[i] = EMPTY;
                alpha = std::max(alpha, best);
                if (beta <= alpha) break; 
            }
        }
        return best;
    } else {
        int best = 10000000;
        for (int i = 0; i < N * N; ++i) {
            if (board[i] == EMPTY) {
                board[i] = HUMAN;
                best = std::min(best, minimax(depth + 1, true, alpha, beta));
                board[i] = EMPTY;
                beta = std::min(beta, best);
                if (beta <= alpha) break;
            }
        }
        return best;
    }
}

int AdvancedTicTacToe::getRandomMove() {
    std::vector<int> emptySpots;
    for (int i = 0; i < N * N; ++i) {
        if (board[i] == EMPTY) {
            emptySpots.push_back(i);
        }
    }
    if (emptySpots.empty()) return -1;
    std::uniform_int_distribution<> distr(0, emptySpots.size() - 1);
    return emptySpots[distr(rng)];
}

int AdvancedTicTacToe::findBestMove() {
    if (currentDifficulty == Difficulty::EASY) {
        return getRandomMove();
    }

    if (currentDifficulty == Difficulty::MEDIUM) {
        std::uniform_int_distribution<> blunderDistr(1, 100);
        bool actsWisely = (blunderDistr(rng) <= 40); 

        if (actsWisely) {
            for (int i = 0; i < N * N; ++i) {
                if (board[i] == EMPTY) {
                    board[i] = AI;
                    bool isTerminal = false;
                    evaluateBoard(isTerminal);
                    board[i] = EMPTY;
                    if (isTerminal) return i; 
                }
            }
            for (int i = 0; i < N * N; ++i) {
                if (board[i] == EMPTY) {
                    board[i] = HUMAN;
                    bool isTerminal = false;
                    evaluateBoard(isTerminal);
                    board[i] = EMPTY;
                    if (isTerminal) return i; 
                }
            }
        }

        std::uniform_int_distribution<> choiceDistr(1, 100);
        if (choiceDistr(rng) <= 80) { 
            return getRandomMove(); 
        }
    }

    int bestVal = -10000000;
    int bestMove = -1;

    for (int i = 0; i < N * N; ++i) {
        if (board[i] == EMPTY) {
            board[i] = AI;
            int moveVal = minimax(0, false, -10000000, 10000000);
            board[i] = EMPTY;

            if (moveVal > bestVal) {
                bestMove = i;
                bestVal = moveVal;
            }
        }
    }
    return bestMove;
}

void AdvancedTicTacToe::selectSettings() {
    int choice = 0;
    std::cout << "=========================================\n";
    std::cout << "    Dynamic N x N Adversarial AI Engine   \n";
    std::cout << "=========================================\n";
    
    std::cout << "Enter board dimension size N (e.g., 3 for 3x3, 4 for 4x4): ";
    while (!(std::cin >> N) || N < 3 || N > 6) {
        std::cout << "Please choose a stable board dimension between 3 and 6: ";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }

    std::cout << "\nSelect AI Difficulty:\n";
    std::cout << "1. Easy   (Random placement)\n";
    std::cout << "2. Medium (Casual: Casual positioning, frequent blunders)\n";
    std::cout << "3. Hard   (Maximum Lookahead Search)\n";
    std::cout << "Choose an option (1-3): ";
    while (!(std::cin >> choice) || choice < 1 || choice > 3) {
        std::cout << "Invalid choice. Please enter 1, 2, or 3: ";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
    currentDifficulty = static_cast<Difficulty>(choice);

    if (currentDifficulty == Difficulty::MEDIUM) {
        maxDepth = 2; 
    } else {
        if (N == 3) maxDepth = 9;       
        else if (N == 4) maxDepth = 5;  
        else maxDepth = 4;              
    }

    board.assign(N * N, EMPTY);
    precalculateWinningLines();
}

void AdvancedTicTacToe::play() {
    selectSettings();

    std::cout << "\nGame initialized. You are '" << RED << "X" << RESET << "'. AI is '" << BLUE << "O" << RESET << "'.\n";
    printBoard();

    bool isTerminal = false;
    while (isMovesLeft()) {
        evaluateBoard(isTerminal);
        if (isTerminal) break;

        int move;
        while (true) {
            std::cout << "Your move (1-" << (N * N) << "): ";
            if (std::cin >> move && move >= 1 && move <= (N * N) && board[move - 1] == EMPTY) {
                board[move - 1] = HUMAN;
                break;
            }
            std::cout << "Invalid move selection. Try again.\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }

        printBoard();
        
        evaluateBoard(isTerminal);
        if (!isMovesLeft() || isTerminal) break;

        std::cout << "AI executing predictive lookahead...\n";
        int aiMove = findBestMove();
        if (aiMove != -1) {
            board[aiMove] = AI;
        }
        
        printBoard();
    }

    int finalScore = evaluateBoard(isTerminal);
    if (finalScore >= 500000) {
        std::cout << BLUE << "The AI wins!" << RESET << "\n";
    } else if (finalScore <= -500000) {
        std::cout << RED << "You won!" << RESET << " Excellent play!\n";
    } else {
        std::cout << "It's a draw! Perfect convergence.\n";
    }
}