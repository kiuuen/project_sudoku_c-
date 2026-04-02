#include <vector>
#include <iostream>
#include <set>
#include <cstdlib>
#include <math.h>
#pragma GCC diagnostic ignored "-Wconversion"
#pragma GCC diagnostic ignored "-Wsign-conversion"
#pragma GCC diagnostic ignored "-Wsign-compare"

class sudoku {
    private:
        const int difficulty;
        std::vector<std::vector<int>> board; 
        const int N;
        bool debugMode = false;
    public:
        void setDebugMode(bool mode) {
            this->debugMode = mode;
        }
        void sudokuGenerator() {
            int r;
            for (int row = 0; row < N; row++) {
                for (int col = 0; col < N; col++) {
                    bool exit = false;
                    do { // generates a random number until is legit (do cause need to do it first then check)
                    r = (rand() % (N + this->difficulty));
                    if (this->debugMode) {
                        std::cout << "Trying the random num: " << r << std::endl;
                    }
                    if (r > N) {
                        r = 0; // more difficulty, more chance to be a blank square
                        }
                    if (r == 0) {
                    if (this->debugMode){
                        std::cout << "Inserting the random num " << 0 << " in the position (" << row << ", " << col << ")" << std::endl;
                    }
                    exit = true;
                        this->board[row][col] = r;
                        continue;
                    } else {
                        this->board[row][col] = r;
                        if (!isLegit(row, col)) {
                            exit = false;
                            continue;
                        }
                        if (this->debugMode){
                        std::cout << "Inserting the random num" << r << " in the position (" << row << ", " << col << ")" << std::endl;
                        exit = true;
                    }
                }
                    } while (!exit);
                }
            }
        }
        bool isLegit(const size_t ORIGINAL_ROW, const size_t ORIGINAL_COLUMN) { // check if the number is legit in that position
            if (this->debugMode) {
                std::cout << "isLegit() begin " << std::endl;
            }
            // "N" its gonna be the N size of the board
            int maskSize = (N + 31)/32;
            std::vector<int> maskRow(maskSize, 0);
            std::vector<int> maskCol(maskSize, 0);
            std::vector<int> maskSubGrid(maskSize, 0);
            size_t subGridSize = static_cast<int>(sqrt(N));
            int bit, row, col, num = this->board[ORIGINAL_ROW][ORIGINAL_COLUMN];
            if (num == 0) {
                return true;
            }
            size_t index;
            size_t startRow = ORIGINAL_ROW - (ORIGINAL_ROW % subGridSize);
            size_t startColumn = ORIGINAL_COLUMN - (ORIGINAL_COLUMN % subGridSize);
            for (col = 0; col < N; col++) {
                if (this->debugMode) {
                    std::cout << "Col is: " << col << std::endl;
                }
                int other_num = this->board[ORIGINAL_ROW][col];
                if (other_num!= 0) {
                    index = (other_num - 1) / 32;
                    bit = 1 << ((other_num - 1) % 32);
                    if (maskRow[index] & bit) { // if the and operator (intersection) is different of 0 (so theres a duplicated)
                        if (this->debugMode) {
                            std::cout << "isLegit() returning false" << std::endl;
                        }
                        return false;
                    } else {
                        maskRow[index] |= bit;
                    }
                }
            }
            for (row = 0; row < N; row++) {
                if (this->debugMode) {
                    std::cout << "Row is: " << row << std::endl;
                }
                int other_num = this->board[row][ORIGINAL_COLUMN];
                // its kinda weird but in the row the column increments and in the column the row increments
                if (other_num != 0) {
                    index = (other_num - 1) / 32;
                    bit = 1 << ((other_num - 1) % 32); // just put the number in his site by moving zeros to the left
                    if (maskCol[index] & bit) {// if the and operator (intersection) is different of 0 (so theres a duplicated)
                        if (this->debugMode) {
                            std::cout << "isLegit() returning false" << std::endl;
                        }
                        return false;
                    } else {
                        maskCol[index] |= bit;
                    }
                }
            }
            for (row = startRow; row < (startRow + subGridSize); row++) {
                if (this->debugMode) {
                    std::cout << "Row subgrid is: " << row << std::endl;
                }
                for (col = startColumn; col < (startColumn + subGridSize); col++) {
                    if (this->debugMode) {
                        std::cout << "Col subgrid is: " << col << std::endl;
                    }
                    num = this->board[row][col];
                    if (num != 0) {
                        index = (num - 1) / 32;
                        bit = 1 << ((num - 1) % 32);
                        if (maskSubGrid[index] & bit) {
                        if (this->debugMode) {
                            std::cout << "isLegit() returning false" << std::endl;
                        }
                            return false;
                        }
                        maskSubGrid[index] |= bit;
                    }
                }

            }
            if (this->debugMode) {
                std::cout << "isLegit() returning true" << std::endl;
            }
            return true;
        }
        bool sudokuSolver(size_t indexRow = 0, size_t indexCol = 0) {
            if (this->debugMode) {
                std::cout << "Starting sudoku solver, row: " << indexRow << " col: " <<indexCol << std::endl;
            }
            while (indexRow < N && board[indexRow][indexCol] != 0) {
                indexCol++; 
                if (indexCol == N) {
                    indexCol = 0;
                    indexRow++;
                }
            } // solve the entire row
            if (indexRow == N) { // when reach the end of the squares
                if (this->debugMode) {
                    std::cout << "Sudoku has been solved!" << std::endl;
                }
                return true; // the sudoku is solved
            }
            for (int num = 1; num <= N; num++) {
                board[indexRow][indexCol] = num;
                if (isLegit(indexRow, indexCol)) {
                    if (this->debugMode) {
                        std::cout << "The num " << num << " is legit" << std::endl;
                    }
                if (sudokuSolver(indexRow, indexCol)) {
                if (this->debugMode) {
                    std::cout << "The square in row: " << indexRow << " col: " << indexCol << " returning true" << std::endl;
                }
                return true;
                }
            }
                board[indexRow][indexCol] = 0; // goes back, doesnt need a else cause if its true doestn reach here
            }
        return false;
        }
        void printSudoku() {
            for (int n = 0; n < N; n++) {
                std::cout << "\n";
                for (int m = 0; m < N; m++) {
                    std::cout << this->board[n][m] << "  ";
                }
            }
        }
        void sudokuStartPrintSolvePrint() {
            sudokuGenerator();
            std::cout << "Original sudoku: " << std::endl;
            printSudoku();
            sudokuSolver();
            std::cout << "Sudoku solved: " << std::endl;
            printSudoku();
        }
    sudoku(int difficultyW = 5, std::vector<std::vector<int>> boardW = {}, int NW = 9) : difficulty(difficultyW), board{}, N(NW) {
        if (board.empty()) {
            board = std::vector<std::vector<int>>(N, std::vector<int>(N, 0));
        } else {
            if ((sqrt(boardW.size()) * sqrt(boardW.size())) != boardW.size()) {
                std::cout << "El tablero tiene que ser cuadrado de la forma N * N" << std::endl;
                board = std::vector<std::vector<int>>(N, std::vector<int>(N, 0));
            } else {
                board = boardW;
            }
        }
        srand(time(0));
    };
};
int main() {
    std::cout << "Debug mode? s/n" << std::endl;
    std::string debugInput;
    std::cin >> debugInput;
    sudoku sudoku1;
    if (debugInput == "s") {
        sudoku1.setDebugMode(true);
    }
    sudoku1.sudokuStartPrintSolvePrint();
    return 0;
}