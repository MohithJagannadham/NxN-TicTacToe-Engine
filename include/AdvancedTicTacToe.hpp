#ifndef ADVANCED_TIC_TAC_TOE_HPP
#define ADVANCED_TIC_TAC_TOE_HPP

#include <vector>
#include <string>
#include <random>

class AdvancedTicTacToe {
private:
    const char HUMAN = 'X';
    const char AI = 'O';
    const char EMPTY = ' ';

    const std::string RESET = "\033[0m";
    const std::string RED = "\033[31m";
    const std::string BLUE = "\033[34m";

    int N;                      
    int maxDepth;               
    std::vector<char> board;
    std::vector<std::vector<int>> winningLines; 
    std::mt19937 rng;

    enum class Difficulty { EASY = 1, MEDIUM, HARD };
    Difficulty currentDifficulty;

    void precalculateWinningLines();
    void printBoard() const;
    bool isMovesLeft() const;
    int evaluateBoard(bool& isTerminal) const;
    int minimax(int depth, bool isMax, int alpha, int beta);
    int getRandomMove();
    int findBestMove();
    void selectSettings();

public:
    AdvancedTicTacToe();
    void play();
};

#endif