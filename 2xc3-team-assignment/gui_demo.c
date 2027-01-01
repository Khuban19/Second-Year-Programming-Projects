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
#include "validation.h"
#include <stdio.h>

//help statements for all functionalities/components of project
static const char *HELP_SOLVER ="NAME\n    solver - Sudoku solving and hint generation module\n\nSYNOPSIS\n    ./suji_sudoku --help solver\n\nDESCRIPTION\n    Solves 9x9 Sudoku boards and suggests valid next moves/hints\n    based on the current grid state.\n\nUSED BY\n    gui_demo.c via solve_board() and get_hint().\n";
static const char *HELP_BOARD ="NAME\n    board - Sudoku grid state and puzzle board module\n\nSYNOPSIS\n    ./suji_sudoku --help board\n\nDESCRIPTION\n    Manages 9x9 Sudoku board representation, puzzle initialization,\n    and board operations used across the game.\n\nUSED BY\n    gui_demo.c, validation.c, and solver.c.\n";
static const char *HELP_VALIDATION ="NAME\n    validation - Sudoku move, board, and completion checker\n\nSYNOPSIS\n    ./suji_sudoku --help validation\n\nDESCRIPTION\n    Checks digit bounds (0-9), row/column/3x3 box uniqueness,\n    solution matching in is_valid_move(), and puzzle completion.\n    Returns non-zero when valid and 0 when a rule or solution\n    check fails.\n";
static const char *HELP_GUI ="NAME\n    gui - SDL2 / SDL2_ttf graphical user interface module\n\nSYNOPSIS\n    ./suji_sudoku --help gui\n\nDESCRIPTION\n    Renders the home screen, 9x9 Sudoku board, lives display,\n    timer, and control buttons, and processes mouse and keyboard\n    input through SudokuGUIHooks callbacks.\n";
//prints usage statement
static void print_usage(void)
{
    printf("Usage: ./suji_sudoku [--help [solver|board|validation|gui]]\n");
}
//prints help statements
static int handle_help_args(int argc, char **argv)
{
    if (argc < 2 || strcmp(argv[1], "--help") != 0) {
        return -1; /* Not a --help invocation; run normal GUI */
    }
    // ./suji_sudoku --help
    if (argc == 2) {
        print_usage();
        printf("\nComponents:\n");
        printf("  solver      Puzzle solver and hint helper\n");
        printf("  board       9x9 Sudoku board module\n");
        printf("  validation  Move, board, and completion validator\n");
        printf("  gui         SDL2 graphical interface\n");
        return 0;
    }
    // ./suji_sudoku --help [validation | solver | board | gui]
    const char *topic = argv[2];

    if (strcmp(topic, "solver") == 0) {
        printf("%s", HELP_SOLVER);
        return 0;
    }
    if (strcmp(topic, "board") == 0) {
        printf("%s", HELP_BOARD);
        return 0;
    }
    if (strcmp(topic, "validation") == 0) {
        /* Prefer HELP_VALIDATION from validation.h if defined, else fallback */
        printf("%s\n", HELP_VALIDATION);
        return 0;
    }
    if (strcmp(topic, "gui") == 0) {
        printf("%s", HELP_GUI);
        return 0;
    }

    fprintf(stderr, "Error: unknown component '%s'\n", topic);
    print_usage();
    return 1;
}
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

    return (original_board[row][col] != 0 || board[row][col] == solution[row][col]) ? 1 : 0;
}

static int gui_is_valid_move(void *context, int row, int col, int value)
{
    (void)context;

    if (row < 0 || row >= 9 || col < 0 || col >= 9 || is_fixed(NULL, row, col))
        return 0;

    return is_valid_move(board, solution, row, col, value);
}

static int set_value(void *context, int row, int col, int value)
{
    (void)context;

    if (row < 0 || row >= 9 ||
        col < 0 || col >= 9 ||
        value < 0 || value > 9 ||
        is_fixed(NULL, row, col))
        return 0;
        
    if (value != 0 && !is_valid_move(board, solution, row, col, value))
        return 0;

    board[row][col] = value;
    return 1;
}

static int gui_get_hint(void *context, int *row, int *col, int *value)
{
    (void)context;

    if (row == NULL || col == NULL || value == NULL)
        return 0;

    int copy[9][9];
    memcpy(copy, board, sizeof(copy));
    return get_hint(copy, row, col, value);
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
            if (board[r][c] == 0 || !is_valid_move(board, solution, r, c, board[r][c]))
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

int main(int argc, char **argv)
{
    int help_status = handle_help_args(argc, argv);
    if (help_status >= 0) {
        return help_status;
    }
    memcpy(board, original_board, sizeof(board));

    SudokuGUIHooks hooks = {
        .get_value = get_value,
        .is_fixed = is_fixed,
        .set_value = set_value,
        .is_valid_move = gui_is_valid_move,
        .get_hint = gui_get_hint,
        .solve = solve,
        .reset = reset,
        .is_complete = is_complete,
        .new_game = new_game
    };
    return sudoku_gui_run(&hooks, NULL);
}

