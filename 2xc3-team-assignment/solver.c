/* solver.c
 *
 * Solver module of Suji Sudoku. Solves Sudoku puzzles with a
 * backtracking algorithm and provides the hint feature used by
 * the GUI. Boards are 9*9 int arrays: 1-9 for filled cells and
 * 0 for empty cells.
 *
 * AUTHOR: Sadia Nawshin
 * DATE: December 2026
 * VERSION: 1.0.0
 */
#include <string.h>
#include "solver.h"
#include <stdio.h>

     /*
     * Checks if num can go at (row, col) without breaking Sudoku rules.
     * Returns 1 if allowed, 0 if not.
     * static is  only used inside this file.
     */
static int is_valid_solution(int board[SIZE][SIZE], int row, int col, int num){
  
    // checking the row 
    for (int c = 0; c < SIZE; c++){
        if (board[row][c] == num){
            return 0;
        }
    }

    //checking the column
    for (int r = 0; r < SIZE; r++) {
        if (board[r][col] == num) {
            return 0;
        }
    }

    //Check the 3x3 box
    //Find the top-left corner of the box this cell is in
    int box_row = (row / 3) * 3;
    int box_col = (col / 3) * 3;

    for (int r = box_row; r < box_row + 3; r++) {
        for (int c = box_col; c < box_col + 3; c++) {
            if (board[r][c] == num) {
                return 0;
            }
        }
    }
    return 1;

    
}


static int find_empty(int board[SIZE][SIZE], int *row, int *col)
{
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (board[r][c] == 0) {
                *row = r;
                *col = c;
                return 1;
            }
        }
    }
    return 0;
}


int solve_board(int board[SIZE][SIZE])
{
    int row, col;

    // Base case: no empty cells left, so the puzzle is solved 
    if (!find_empty(board, &row, &col)) {
        return 1;
    }

    // Try numbers 1 to 9 in this empty cell 
    for (int num = 1; num <= 9; num++) {
        if (is_valid_solution(board, row, col, num)) {
            board[row][col] = num;          // make a guess 

            if (solve_board(board)) {       // try to solve the rest 
                return 1;                   // it worked 
            }

            board[row][col] = 0;            // backtrack: undo the guess 
        }
    }

    // No number worked here, so an earlier guess was wrong 
    return 0;
}

int get_hint(int board[SIZE][SIZE], int *row, int *col, int *value){
    int r, c;

    // No empty cells means nothing to hint 
    if (!find_empty(board, &r, &c)) {
        return 0;
    }

    // Solve a copy so the player's board stays unchanged 
    int copy[SIZE][SIZE];
    memcpy(copy, board, sizeof(copy));

    if (!solve_board(copy)) {
        return 0;
    }

    // Give back the empty cell and its answer from the solved copy 
    *row = r;
    *col = c;
    *value = copy[r][c];
    return 1;
}
/* Returns 1 if no given number breaks a row, column or box rule. */
static int board_has_no_conflicts(const int board[SIZE][SIZE])
{
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            int v = board[r][c];
            if (v == 0)
                continue;
            if (v < 1 || v > 9)
                return 0;

            int temp[SIZE][SIZE];
            memcpy(temp, board, sizeof(temp));
            temp[r][c] = 0;               /* ignore the cell itself */
            if (!is_valid_solution(temp, r, c, v))
                return 0;
        }
    }
    return 1;
}

/* Solves the original puzzle (given numbers only), ignoring
 * anything the player typed.
 * original: the puzzle to solve, not modified.
 * result: filled with the full solution on success.
 * Returns 1 on success, 0 if the givens conflict or the
 * puzzle has no solution.
 */

int solve_puzzle(const int original[SIZE][SIZE], int result[SIZE][SIZE])
{
    if (!board_has_no_conflicts(original))
        return 0;

    memcpy(result, original, sizeof(int) * SIZE * SIZE);
    return solve_board(result);
}

/* Gives a hint that stays correct even if the player has
 * typed wrong numbers. Solves the original puzzle, then
 * returns the answer for the first empty cell on the
 * player's current board.
 * original: the puzzle's given numbers, not modified.
 * current: the player's board, not modified.
 * *row, *col, *value are set only if a hint is found.
 * Returns 1 if a hint was found, 0 if there are no empty
 * cells, the pointers are NULL, or the puzzle is unsolvable.
 */
int get_hint_from_original(const int original[SIZE][SIZE],
                           const int current[SIZE][SIZE],
                           int *row, int *col, int *value)
{
    int solution[SIZE][SIZE];

    if (!row || !col || !value)
        return 0;
    if (!solve_puzzle(original, solution))
        return 0;

    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (current[r][c] == 0) {
                *row = r;
                *col = c;
                *value = solution[r][c];
                return 1;
            }
        }
    }
    return 0;   /* no empty cells */
}

/* Prints the help text for the solver module to standard output.
 * Called from the program's --help handling.
 */
void print_solver_help(void)
{
    printf("SOLVER MODULE (solver.c / solver.h)\n\n");
    printf("Solves Sudoku puzzles using backtracking.\n\n");
    printf("Functions:\n");
    printf("  solve_puzzle            Solve the original puzzle (returns 0 if unsolvable)\n");
    printf("  get_hint_from_original  Give the correct number for one empty cell\n");
    printf("  solve_board             Solve a board in place\n\n");
    printf("In the game:\n");
    printf("  Solve Puzzle   fills the whole board with the solution\n");
    printf("  Hint           fills one empty cell (30-second cooldown)\n");
}
