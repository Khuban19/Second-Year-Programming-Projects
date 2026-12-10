/* gui_demo.c
 * Demo of the graphical interface for Suji Sudoku, the team's
 * Sudoku game.
 *
 * AUTHOR: Sadia Nawshin, Yasmini Elshafei, Khuban Fatima , Shahd Safi 
 * DATE: December 10, 2026
 * VERSION: 1.0.0
 */

#include "gui.h"
#include <string.h>
#include "solver.h"
#include <stdio.h>

static const int original_board[9][9] = {
    {5,3,0,0,7,0,0,0,0},
    {6,0,0,1,9,5,0,0,0},
    {0,9,8,0,0,0,0,6,0},
    {8,0,0,0,6,0,0,0,3},
    {4,0,0,8,0,3,0,0,1},
    {7,0,0,0,2,0,0,0,6},
    {0,6,0,0,0,0,2,8,0},
    {0,0,0,4,1,9,0,0,5},
    {0,0,0,0,8,0,0,7,9}
};

static const int solution[9][9] = {
    {5,3,4,6,7,8,9,1,2},
    {6,7,2,1,9,5,3,4,8},
    {1,9,8,3,4,2,5,6,7},
    {8,5,9,7,6,1,4,2,3},
    {4,2,6,8,5,3,7,9,1},
    {7,1,3,9,2,4,8,5,6},
    {9,6,1,5,3,7,2,8,4},
    {2,8,7,4,1,9,6,3,5},
    {3,4,5,2,8,6,1,7,9}
};

static int board[9][9];

static int get_value(void *context, int row, int col)
{
    (void)context;

    if (row < 0 || row >= 9 || col < 0 || col >= 9)
        return 0;

    return board[row][col];
}

static int is_fixed(void *context, int row, int col)
{
    (void)context;

    if (row < 0 || row >= 9 || col < 0 || col >= 9)
        return 0;

    return original_board[row][col] != 0;
}

static int is_valid_move(void *context, int row, int col, int value)
{
    (void)context;

    if (row < 0 || row >= 9 ||
        col < 0 || col >= 9 ||
        value < 1 || value > 9)
        return 0;

    for (int i = 0; i < 9; i++) {
        if (i != col && board[row][i] == value)
            return 0;

        if (i != row && board[i][col] == value)
            return 0;
    }

    int start_row = (row / 3) * 3;
    int start_col = (col / 3) * 3;

    for (int r = start_row; r < start_row + 3; r++) {
        for (int c = start_col; c < start_col + 3; c++) {
            if ((r != row || c != col) &&
                board[r][c] == value)
                return 0;
        }
    }

    return 1;
}

static int set_value(void *context, int row, int col, int value)
{
    (void)context;

    if (row < 0 || row >= 9 ||
        col < 0 || col >= 9 ||
        value < 0 || value > 9 ||
        is_fixed(NULL, row, col))
        return 0;

    board[row][col] = value;
    return 1;
}

static int gui_get_hint(void *context, int *row, int *col, int *value)
{
    (void)context;

    if (row == NULL || col == NULL || value == NULL)
        return 0;

    return get_hint_from_original(original_board, board, row, col, value);
}


static int solve(void *context)
{
    (void)context;

    int copy[9][9];
    memcpy(copy, original_board, sizeof(copy));

    if (!solve_board(copy))
        return 0;

    memcpy(board, copy, sizeof(board));
    return 1;
}

static int reset(void *context)
{
    (void)context;

    memcpy(board, original_board, sizeof(board));

    return 1;
}

static int is_complete(void *context)
{
    (void)context;

    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++) {
            if (board[r][c] == 0 ||
                !is_valid_move(NULL, r, c, board[r][c]))
                return 0;
        }
    }

    return 1;
}

static int new_game(void *context, SudokuDifficulty difficulty)
{
    (void)difficulty;

    return reset(context);
}

int main(int argc, char *argv[])
{
        if (argc > 1) {
        if (strcmp(argv[1], "--help") == 0) {
            printf("Usage: suji [--help]\n\n");
            printf("Suji Sudoku: a Sudoku game with three difficulty levels,\n");
            printf("hints and a puzzle solver.\n\n");
            printf("Options:\n");
            printf("  --help    Show this help message and exit\n\n");
            print_solver_help();
            return 0;
        }

        fprintf(stderr, "suji: unknown option '%s'\nTry 'suji --help'.\n",
                argv[1]);
        return 1;
    }

    memcpy(board, original_board, sizeof(board));

    SudokuGUIHooks hooks = {
        .get_value = get_value,
        .is_fixed = is_fixed,
        .set_value = set_value,
        .is_valid_move = is_valid_move,
        .get_hint = gui_get_hint,
        .solve = solve,
        .reset = reset,
        .is_complete = is_complete,
        .new_game = new_game
    };

    return sudoku_gui_run(&hooks, NULL);
}

