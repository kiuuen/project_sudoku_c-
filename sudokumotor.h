#ifndef SUDOKUMOTOR_H
#define SUDOKUMOTOR_H
#include <cstdlib>
#include <vector>
#include <math.h>
#include <QTimer>
#pragma GCC diagnostic ignored "-Wconversion"
#pragma GCC diagnostic ignored "-Wsign-conversion"
#pragma GCC diagnostic ignored "-Wsign-compare"

class sudoku {
private:
    const int difficulty;
    std::vector<std::vector<int>> board;
    const int N;
    std::vector<std::vector<int>> UserBoard;
    bool debugMode = false;
    int subGridSize = sqrt(N);
public:
    void setDebugMode(bool mode);
    void sudokuGenerator();
    bool isLegit(const size_t ORIGINAL_ROW, const size_t ORIGINAL_COLUMN);
    bool sudokuSolver(size_t indexRow, size_t indexCol);
    void printSudoku();
    void generateUserBoard();
    int getNum(int row, int col);
    int getNumUserBoard(int row, int col);
    void setNumUserBoard(int row, int col);
    std::vector<std::vector<int>>& getUserBoard();
    std::vector<std::vector<int>>& getBoard();
    int getN();
    int getSubGridSize();
    QString getDifficultyString();
    sudoku(int difficultyW = 10, std::vector<std::vector<int>> boardW = {}, int NW = 9);
};
#endif // SUDOKUMOTOR_H
