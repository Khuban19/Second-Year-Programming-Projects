
#ifndef BOARD_H
#define BOARD_H

#include <stdbool.h>

#define BOARD_SIZE 9

/* Available Sudoku difficulty levels */
typedef enum {
    BOARD_EASY = 0,
    BOARD_MEDIUM = 1,
    BOARD_HARD = 2
} BoardDifficulty;

typedef struct {
    int current[BOARD_SIZE][BOARD_SIZE];
    int original[BOARD_SIZE][BOARD_SIZE];
    int solution[BOARD_SIZE][BOARD_SIZE];
    bool fixed[BOARD_SIZE][BOARD_SIZE];
} SudokuBoard;

/* Initialize an empty Sudoku board */
void board_init(SudokuBoard *board);

/* Load a Sudoku puzzle */
bool board_load(SudokuBoard *board,
                const int puzzle[BOARD_SIZE][BOARD_SIZE]);

/* Load a puzzle together with its solution */
bool board_load_with_solution(
    SudokuBoard *board,
    const int puzzle[BOARD_SIZE][BOARD_SIZE],
    const int solution[BOARD_SIZE][BOARD_SIZE]);

/* Load a randomly selected puzzle for a difficulty */
bool board_load_random(SudokuBoard *board,
                       BoardDifficulty difficulty);

/* Copy the solution into another array */
void board_copy_solution(
    const SudokuBoard *board,
    int destination[BOARD_SIZE][BOARD_SIZE]);

/* Update a cell */
bool board_set_value(SudokuBoard *board, int row, int col, int value);

/* Get the value stored in a cell */
int board_get_value(const SudokuBoard *board, int row, int col);

/* Check whether a cell was originally provided */
bool board_is_fixed(const SudokuBoard *board, int row, int col);

/* Check whether a cell is empty */
bool board_is_empty(const SudokuBoard *board, int row, int col);

/* Count the number of empty cells */
int board_count_empty(const SudokuBoard *board);

/* Reset the board to its original puzzle */
void board_reset(SudokuBoard *board);

/* Allow other modules to access the current board */
const int (*board_get_current(const SudokuBoard *board))[BOARD_SIZE];

/* Copy the current board into another array */
void board_copy_current(const SudokuBoard *board,
                        int destination[BOARD_SIZE][BOARD_SIZE]);

#endif

