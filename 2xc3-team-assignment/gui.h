#ifndef GUI_H
#define GUI_H

typedef enum {
    SUDOKU_EASY = 0,
    SUDOKU_MEDIUM = 1,
    SUDOKU_HARD = 2
} SudokuDifficulty;

typedef struct {
    int (*get_value)(void *context, int row, int col);
    int (*is_fixed)(void *context, int row, int col);
    int (*set_value)(void *context, int row, int col, int value);
    int (*is_valid_move)(void *context, int row, int col, int value);
    int (*get_hint)(void *context, int *row, int *col, int *value);
    int (*solve)(void *context);
    int (*reset)(void *context);
    int (*is_complete)(void *context);
    int (*new_game)(void *context, SudokuDifficulty difficulty);
} SudokuGUIHooks;

int sudoku_gui_run(const SudokuGUIHooks *hooks, void *context);

#endif
