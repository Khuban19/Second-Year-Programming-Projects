/*
 * The validation feature of the Suji Sudoku game checks the given numbers for validity such as being single-digit whole numbers 
 * (1-9, with 0 indicating an empty cell) unique to their row, column and box (3 x 3). It also ensures that all numbers 
 * in the completed grid are correct. The feautre is launched when the user provides input to main, main redirects input to 
 * validator to check. Incase of any error, validation returns 0 so main can print out error to user.
 * The validator also recognizes when the board is complete so it redirects to main to display game end to user.
 * AUTHOR: Khuban Fatima
 * DATE: December 2026
 * VERSION: 1.0.0
 */

#include "validation.h"

/* Checks that num is between 0 and 9 */
int is_valid_number(int num) 
{
    if (num >= 0 && num <= 9) 
    {
        return 1; //exit success
    }
    return 0; //failure
}

/* Checks one row for duplicate numbers (ignoring 0s) */
int check_row(int board[9][9], int r) 
{
    int c1, c2;
    for (c1 = 0; c1 < 9; c1++) 
    {
        if (board[r][c1] != 0) 
        {
            for (c2 = c1 + 1; c2 < 9; c2++) 
            {
                if (board[r][c1] == board[r][c2]) 
                {
                    return 0;
                }
            }
        }
    }
    return 1;
}

/* Checks one column for duplicate numbers (ignoring 0s) */
int check_col(int board[9][9], int c) 
{
    int r1, r2;
    for (r1 = 0; r1 < 9; r1++) 
    {
        if (board[r1][c] != 0) 
        {
            for (r2 = r1 + 1; r2 < 9; r2++) 
            {
                if (board[r1][c] == board[r2][c]) 
                {
                    return 0;
                }
            }
        }
    }
    return 1;
}

/* Checks one 3x3 box for duplicate numbers (ignoring 0s) */
int check_box(int board[9][9], int start_r, int start_c) 
{
    int r1, c1, r2, c2;
    for (r1 = start_r; r1 < start_r + 3; r1++) 
    {
        for (c1 = start_c; c1 < start_c + 3; c1++) 
        {
            if (board[r1][c1] != 0) 
            {
                for (r2 = start_r; r2 < start_r + 3; r2++) 
                {
                    for (c2 = start_c; c2 < start_c + 3; c2++) 
                    {
                        if (!(r1 == r2 && c1 == c2) && board[r1][c1] == board[r2][c2]) 
                        {
                            return 0;
                        }
                    }
                }
            }
        }
    }
    return 1;
}

/* Checks if placing num at row r, col c follows the rules */
int is_valid_move(int board[9][9], const int solution[9][9], int r, int c, int num)
{
    int box_r, box_c;
    if (!board || !solution || r < 0 || r >= 9 || c < 0 || c >= 9) //checks entry against preloaded solution
    {
        return 0;
    }
    if (!is_valid_number(num))
    {
        return 0;
    }
    if (num == 0)
    {
        return 1;
    }
    if (solution[r][c] != num)
    {
        return 0;
    }
    /* Check if num already appears in col c */
    for (int col = 0; col < 9; col++)
    {
        if (col != c && board[r][col] == num)
        {
            return 0;
        }
    }
    /* Check if num already appears in row r */
    for (int row = 0; row < 9; row++)
    {
        if (row != r && board[row][c] == num)
        {
            return 0;
        }
    }
    box_r = (r / 3) * 3;
    box_c = (c / 3) * 3;
    /* Check if num already appears in the 3x3 box */
    for (int row = box_r; row < box_r + 3; row++)
    {
        for (int col = box_c; col < box_c + 3; col++)
        {
            if (!(row == r && col == c) && board[row][col] == num)
            {
                return 0;
            }
        }
    }
    return 1;
}


/* Checks all rows, columns, and 3x3 boxes on the board */
int is_board_valid(int board[9][9]) 
{
    for (int i = 0; i < 9; i++) 
    {
        if (!check_row(board, i)) //if row is not valid then return failure
        {
            return 0;
        }
        if (!check_col(board, i)) // if column is not valid, return failure
        {
            return 0;
        }
    }
    for (int r = 0; r < 9; r += 3) //row
    {
        for (int c = 0; c < 9; c += 3) //column
        {
            if (!check_box(board, r, c)) //check each box for validity
            {
                return 0;
            }
        }
    }
    return 1;
}


/* Checks if there are no 0s left and the board is valid */
int is_puzzle_complete(int board[9][9]) 
{
    int r, c;
    for (r = 0; r < 9; r++) 
    {
        for (c = 0; c < 9; c++) 
        {
            if (board[r][c] < 1 || board[r][c] > 9) 
            {
                return 0;
            }
        }
    }
    return is_board_valid(board);
}
