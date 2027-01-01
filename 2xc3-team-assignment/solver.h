#ifndef SOLVER_H
#define SOLVER_H

// Size of the Sudoku board (9 * 9). 
#ifndef SIZE
#define SIZE 9
#endif

/*
 * The board is a 9x9 array of ints.
 * Filled cells hold 1-9. Empty cells hold 0.
 */


//int is_valid_move(int board[SIZE][SIZE], int row, int col, int num);

/*
 * Solves the entire board using backtracking and fills it in.
 * Returns 1 if a solution was found, 0 if the puzzle has no solution.
 */
int solve_board(int board[SIZE][SIZE]);

/*
 * Finds one empty cell and its correct number, without changing the board.
 * The answer is stored in *row, *col, and *value.
 * Returns 1 if a hint was found, 0 if there are no empty cells
 * or if the puzzle has no solution.
 */
int get_hint(int board[SIZE][SIZE], int *row, int *col, int *value);

/*
 * Solves the ORIGINAL puzzle (givens only) and writes the full solution
 * into result. Ignores anything the player typed.
 * Returns 1 on success, 0 if the puzzle is invalid or has no solution.
 */
int solve_puzzle(const int original[SIZE][SIZE], int result[SIZE][SIZE]);

/*
 * Hint based on the original puzzle's solution: finds the first empty
 * cell on the player's current board and returns its correct number.
 * Works even if the player has typed wrong numbers elsewhere.
 * Returns 1 if a hint was found, 0 if no empty cells or no solution.
 */
int get_hint_from_original(const int original[SIZE][SIZE],
                           const int current[SIZE][SIZE],
                           int *row, int *col, int *value);

/* Prints usage/help text for the solver component. */
void print_solver_help(void);

#endif