#include <stddef.h>
#include "board.h"

/* Initialize an empty Sudoku board */
void board_init(SudokuBoard *board)
{
    if (board == NULL) {
        return;
    }

    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            board->current[row][col] = 0;
            board->original[row][col] = 0;
            board->fixed[row][col] = false;
        }
    }
}

/* Load a Sudoku puzzle */
bool board_load(SudokuBoard *board,
                const int puzzle[BOARD_SIZE][BOARD_SIZE])
{
    if (board == NULL || puzzle == NULL) {
        return false;
    }

    /* Check that every number is between 0 and 9 */
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (puzzle[row][col] < 0 ||
                puzzle[row][col] > 9) {
                return false;
            }
        }
    }

    /* Store the original puzzle and initialize the board */
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {

            board->original[row][col] = puzzle[row][col];
            board->current[row][col] = puzzle[row][col];

            /* Non-zero original values cannot be changed */
            board->fixed[row][col] = (puzzle[row][col] != 0);
        }
    }

    return true;
}

/* Update a cell on the Sudoku board */
bool board_set_value(SudokuBoard *board, int row, int col, int value)
{
    if (board == NULL) {
        return false;
    }

    /* Check that the position is within the board */
    if (row < 0 || row >= BOARD_SIZE ||
        col < 0 || col >= BOARD_SIZE) {
        return false;
    }

    /* Only allow numbers between 0 and 9 */
    if (value < 0 || value > 9) {
        return false;
    }

    /* Prevent users from changing original puzzle numbers */
    if (board->fixed[row][col]) {
        return false;
    }

    /* Update the selected cell */
    board->current[row][col] = value;

    return true;
}

/* Get the value stored in a cell */
int board_get_value(const SudokuBoard *board, int row, int col)
{
    if (board == NULL ||
        row < 0 || row >= BOARD_SIZE ||
        col < 0 || col >= BOARD_SIZE) {
        return -1;
    }

    return board->current[row][col];
}

/* Check whether a cell contains an original puzzle number */
bool board_is_fixed(const SudokuBoard *board, int row, int col)
{
    if (board == NULL ||
        row < 0 || row >= BOARD_SIZE ||
        col < 0 || col >= BOARD_SIZE) {
        return false;
    }

    return board->fixed[row][col];
}

/* Check whether a cell is empty */
bool board_is_empty(const SudokuBoard *board, int row, int col)
{
    if (board == NULL ||
        row < 0 || row >= BOARD_SIZE ||
        col < 0 || col >= BOARD_SIZE) {
        return false;
    }

    return board->current[row][col] == 0;
}

/* Count the number of empty cells */
int board_count_empty(const SudokuBoard *board)
{
    if (board == NULL) {
        return -1;
    }

    int count = 0;

    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {

            if (board->current[row][col] == 0) {
                count++;
            }
        }
    }

    return count;
}

/* Reset the board to its original state */
void board_reset(SudokuBoard *board)
{
    if (board == NULL) {
        return;
    }

    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {

            board->current[row][col] = board->original[row][col];
        }
    }
}

/* Allow other modules to access the current board */
const int (*board_get_current(const SudokuBoard *board))[BOARD_SIZE]
{
    if (board == NULL) {
        return NULL;
    }

    return board->current;
}

/* Copy the current board into another array */
void board_copy_current(const SudokuBoard *board,
                        int destination[BOARD_SIZE][BOARD_SIZE])
{
    if (board == NULL || destination == NULL) {
        return;
    }

    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {

            destination[row][col] = board->current[row][col];
        }
    }
}

