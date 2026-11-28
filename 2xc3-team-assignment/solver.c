#include <string.h>
#include "solver.h"
//#include <stdio.h>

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

    /* Base case: no empty cells left, so the puzzle is solved */
    if (!find_empty(board, &row, &col)) {
        return 1;
    }

    /* Try numbers 1 to 9 in this empty cell */
    for (int num = 1; num <= 9; num++) {
        if (is_valid(board, row, col, num)) {
            board[row][col] = num;          /* make a guess */

            if (solve_board(board)) {       /* try to solve the rest */
                return 1;                   /* it worked */
            }

            board[row][col] = 0;            /* backtrack: undo the guess */
        }
    }

    /* No number worked here, so an earlier guess was wrong */
    return 0;

int get_hint(int board[SIZE][SIZE], int *row, int *col, int *value)
{
    int r, c;

    /* No empty cells means nothing to hint */
    if (!find_empty(board, &r, &c)) {
        return 0;
    }

    /* Solve a copy so the player's board stays unchanged */
    int copy[SIZE][SIZE];
    memcpy(copy, board, sizeof(copy));

    if (!solve_board(copy)) {
        return 0;
    }

    /* Give back the empty cell and its answer from the solved copy */
    *row = r;
    *col = c;
    *value = copy[r][c];
    return 1;
}

/* int main(void){
    int board[SIZE][SIZE] = {0};   //empty board 
    board[0][3] = 5;               //put a 5 in row 0 

    printf("%d\n", is_valid_solution(board, 0, 7, 5)); //same row: expect 0 
    printf("%d\n", is_valid_solution(board, 6, 3, 5)); //same column: expect 0 
    printf("%d\n", is_valid_solution(board, 4, 0, 5)); //different row and column: expect 1 
    return 0;
}
*/