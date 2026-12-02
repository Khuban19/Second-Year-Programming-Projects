
#ifndef VALIDATION_H
#define VALIDATION_H

extern char *HELP_VALIDATION;

/* Checks if a number is between 0 and 9 */
int is_valid_number(int num);

/* Checks if row r has no repeated numbers */
int check_row(int board[9][9], int r);

/* Checks if column c has no repeated numbers */
int check_col(int board[9][9], int c);

/* Checks if the 3x3 box has no duplicates */
int check_box(int board[9][9], int start_r, int start_c);

/* Checks if placing num at (r, c) is allowed */
int is_valid_move(int board[9][9], int r, int c, int num);

/* Checks if the whole board has no rule breaks */
int is_board_valid(int board[9][9]);

/* Checks if the board is completely filled and valid */
int is_puzzle_complete(int board[9][9]);

#endif
