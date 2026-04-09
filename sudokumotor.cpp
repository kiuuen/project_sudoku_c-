#include "sudokumotor.h"
#include <iostream>
    void sudoku::setDebugMode(bool mode) {
        this->debugMode = mode;
    }
    bool sudoku::isLegit(const size_t ORIGINAL_ROW, const size_t ORIGINAL_COLUMN) { // check if the number is legit in that position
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
        bool sudoku::sudokuSolver(size_t indexRow = 0, size_t indexCol = 0) {
        int chosen_num;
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
        int maskSize = (N + 31)/32; // random number generator, so now are trillions of possible sudokus
        std::vector<int> maskTemp(maskSize, 0);
        int remainingOptions = N;
        for (int k = 0; k < N; k++) {
            int r_index = (rand() % remainingOptions);
            int count = 0;
            chosen_num = 0;
            for (int num = 1; num <= N; num++) {
                size_t idx = (num - 1) / 32;
                int bit = 1 << ((num - 1) % 32);
                if ((maskTemp[idx] & bit) == 0) {
                    if (count == r_index) {
                        chosen_num = num;
                        maskTemp[idx] |= bit;
                        break;
                    }
                    count++;
                }
            }
            remainingOptions--;
            board[indexRow][indexCol] = chosen_num;
            if (isLegit(indexRow, indexCol)) {
                if (this->debugMode) {
                    std::cout << "The num " << chosen_num << " is legit" << std::endl;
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
    void sudoku::printSudoku() {
        for (int n = 0; n < N; n++) {
            std::cout << "\n";
            for (int m = 0; m < N; m++) {
                std::cout << this->board[n][m] << "  ";
            }
        }
    }
    void sudoku::generateUserBoard() {
        this->UserBoard = this->board;
        for (int row = 0; row < N; row++) {
            for (int col = 0; col < N; col++) {
                int random = ((rand() % (N + difficulty)));
                if (random > N) {
                    random = 0; // more difficulty, more chance to be a blank square
                }
                if (random == 0) {
                    UserBoard[row][col] = 0;
                } else {
                    continue;
                }
            }
        }
    }
    int sudoku::getNum(int row, int col) {
        return this->board[row][col];
    }
    int sudoku::getNumUserBoard(int row, int col) {
        return this->UserBoard[row][col];
    }
    void sudoku::setNumUserBoard(int row, int col) {
        UserBoard[row][col] = board[row][col];
    }
    std::vector<std::vector<int>>& sudoku::getUserBoard(){
        return this->UserBoard;
    }
    std::vector<std::vector<int>>& sudoku::getBoard() {
        return this->board;
    }
    int sudoku::getN() {
        return this->N;
    }
    int sudoku::getSubGridSize() {
        return this->subGridSize;
    }
    QString sudoku::getDifficultyString() {
        if (this->difficulty == 10) {
            return "easy";
        } else if (this->difficulty == 15) {
            return "medium";
        } else if (this->difficulty == 20) {
            return "hard";
        } else if (this->difficulty == 25) {
            return "expert";
        } else if (this->difficulty == 30) {
            return "impossible";
        } else {
            return "mega impossible";
        }
        return "dont know";
    }
    sudoku::sudoku(int difficultyW, std::vector<std::vector<int>> boardW, int NW) : difficulty(difficultyW), board{}, N(NW) {
        if (board.empty()) {
            board = std::vector<std::vector<int>>(N, std::vector<int>(N, 0));
            sudokuSolver();
            generateUserBoard();
        } else {
            if ((sqrt(boardW.size()) * sqrt(boardW.size())) != boardW.size()) {
                board = std::vector<std::vector<int>>(N, std::vector<int>(N, 0));
                sudokuSolver();
                generateUserBoard();
            } else {
                board = boardW;
                sudokuSolver();
                generateUserBoard();
            }
        }
    };