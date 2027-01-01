#include <stddef.h>
#include <stdlib.h>
#include <time.h>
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
	    board->solution[row][col] = 0;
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
	    board->solution[row][col] = 0;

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
/* Existing puzzle used as the base for generating different boards */
static const int base_puzzle[BOARD_SIZE][BOARD_SIZE] = {
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 6, 0},
    {8, 0, 0, 0, 6, 0, 0, 0, 3},
    {4, 0, 0, 8, 0, 3, 0, 0, 1},
    {7, 0, 0, 0, 2, 0, 0, 0, 6},
    {0, 6, 0, 0, 0, 0, 2, 8, 0},
    {0, 0, 0, 4, 1, 9, 0, 0, 5},
    {0, 0, 0, 0, 8, 0, 0, 7, 9}
};

/* Correct solution for the base puzzle */
static const int base_solution[BOARD_SIZE][BOARD_SIZE] = {
    {5, 3, 4, 6, 7, 8, 9, 1, 2},
    {6, 7, 2, 1, 9, 5, 3, 4, 8},
    {1, 9, 8, 3, 4, 2, 5, 6, 7},
    {8, 5, 9, 7, 6, 1, 4, 2, 3},
    {4, 2, 6, 8, 5, 3, 7, 9, 1},
    {7, 1, 3, 9, 2, 4, 8, 5, 6},
    {9, 6, 1, 5, 3, 7, 2, 8, 4},
    {2, 8, 7, 4, 1, 9, 6, 3, 5},
    {3, 4, 5, 2, 8, 6, 1, 7, 9}
};

/* Remember the last selected puzzle for each difficulty */
static int last_selected[3] = {-1, -1, -1};

/* Load a puzzle and its matching solution */
bool board_load_with_solution(
    SudokuBoard *board,
    const int puzzle[BOARD_SIZE][BOARD_SIZE],
    const int solution[BOARD_SIZE][BOARD_SIZE])
{
    if (board == NULL || puzzle == NULL || solution == NULL) {
        return false;
    }

    /* Check that the solution contains only numbers from 1 to 9 */
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (solution[row][col] < 1 ||
                solution[row][col] > 9) {
                return false;
            }

            /* Every given puzzle number must match the solution */
            if (puzzle[row][col] != 0 &&
                puzzle[row][col] != solution[row][col]) {
                return false;
            }
        }
    }

    if (!board_load(board, puzzle)) {
        return false;
    }

    /* Store the matching solution */
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            board->solution[row][col] = solution[row][col];
        }
    }

    return true;
}

/* Copy the stored solution into another array */
void board_copy_solution(
    const SudokuBoard *board,
    int destination[BOARD_SIZE][BOARD_SIZE])
{
    if (board == NULL || destination == NULL) {
        return;
    }

    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            destination[row][col] = board->solution[row][col];
        }
    }
}

/* Generate a different version of the base puzzle */
bool board_load_random(SudokuBoard *board,
                       BoardDifficulty difficulty)
{
    if (board == NULL ||
        difficulty < BOARD_EASY ||
        difficulty > BOARD_HARD) {
        return false;
    }

    /* Each difficulty has three available puzzle versions */
    const int puzzle_count = 3;

    static bool random_seeded = false;

    if (!random_seeded) {
        srand((unsigned int)time(NULL));
        random_seeded = true;
    }

    /* Select a random puzzle without repeating the previous one */
    int selected = rand() % puzzle_count;

    if (selected == last_selected[difficulty]) {
        selected = (selected + 1) % puzzle_count;
    }

    last_selected[difficulty] = selected;

    /* Give each difficulty its own set of three transformations */
    int shift = (difficulty * puzzle_count) + selected + 1;

    int puzzle[BOARD_SIZE][BOARD_SIZE];
    int solution[BOARD_SIZE][BOARD_SIZE];

    /* Change the digit labels while preserving the Sudoku structure */
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {

            int puzzle_value = base_puzzle[row][col];
            int solution_value = base_solution[row][col];

            if (puzzle_value == 0) {
                puzzle[row][col] = 0;
            } else {
                puzzle[row][col] =
                    ((puzzle_value - 1 + shift) % 9) + 1;
            }

            solution[row][col] =
                ((solution_value - 1 + shift) % 9) + 1;
        }
    }

    return board_load_with_solution(board, puzzle, solution);
}
