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

#endif