#include <stddef.h>
#include <stdio.h>
#include "validation.h"
#include "solver.h"
#include "board.h"

int main(void)
{
    int board[9][9] = {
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

    const int solution[9][9] = {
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

    int solved_board[9][9] = {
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

    /* ================= Validation cases ================= */
    printf("Valid number 0? %d (expected 1)\n", is_valid_number(0));
    printf("Valid number 9? %d (expected 1)\n", is_valid_number(9));
    printf("Valid number -1? %d (expected 0)\n", is_valid_number(-1));
    printf("Valid number 10? %d (expected 0)\n", is_valid_number(10));

    printf("Check row 0? %d (expected 1)\n", check_row(board, 0));
    printf("Check col 0? %d (expected 1)\n", check_col(board, 0));
    printf("Check box (0, 0)? %d (expected 1)\n", check_box(board, 0, 0));

    printf("Board valid? %d (expected 1)\n", is_board_valid(board));
    printf("Can put 4 at (0, 2)? %d (expected 1)\n",
           is_valid_move(board, solution, 0, 2, 4));
    printf("Can clear (0, 2) with 0? %d (expected 1)\n",
           is_valid_move(board, solution, 0, 2, 0));
    printf("Can put 7 at (0, 2) [valid rule, wrong solution]? %d (expected 0)\n",
           is_valid_move(board, solution, 0, 2, 7));
    printf("Can put 5 at (0, 2) [row/solution mismatch]? %d (expected 0)\n",
           is_valid_move(board, solution, 0, 2, 5));
    printf("Move out of bounds (-1, 0)? %d (expected 0)\n",
           is_valid_move(board, solution, -1, 0, 4));
    printf("Move invalid number 12? %d (expected 0)\n",
           is_valid_move(board, solution, 0, 2, 12));

    /* Duplicate row, column, and box checks */
    int dup_board[9][9];
    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++) {
            dup_board[r][c] = board[r][c];
        }
    }
    dup_board[0][2] = 5; /* duplicate 5 in row 0 */
    printf("Dup row 0 check? %d (expected 0)\n", check_row(dup_board, 0));
    printf("Dup board valid? %d (expected 0)\n", is_board_valid(dup_board));

    dup_board[0][2] = 0;
    dup_board[2][0] = 5; /* duplicate 5 in col 0 */
    printf("Dup col 0 check? %d (expected 0)\n", check_col(dup_board, 0));

    dup_board[2][0] = 0;
    dup_board[1][1] = 5; /* duplicate 5 in box (0, 0) */
    printf("Dup box (0, 0) check? %d (expected 0)\n", check_box(dup_board, 0, 0));

    printf("Unfinished puzzle complete? %d (expected 0)\n",
           is_puzzle_complete(board));
    printf("Solved puzzle complete? %d (expected 1)\n",
           is_puzzle_complete(solved_board));

    /* ================= Board cases ================= */
    SudokuBoard sb;
    board_init(&sb);
    board_init(NULL); /* NULL safety check */
    printf("Board init empty count? %d (expected 81)\n", board_count_empty(&sb));
    printf("NULL board empty count? %d (expected -1)\n", board_count_empty(NULL));
    printf("NULL board get_current? %d (expected 1)\n", board_get_current(NULL) == NULL);

    printf("Board load? %d (expected 1)\n", board_load(&sb, board));
    printf("Board load NULL? %d (expected 0)\n", board_load(NULL, board));
    printf("Board initial empty count? %d (expected 51)\n", board_count_empty(&sb));
    printf("Cell (0, 0) fixed? %d (expected 1), value? %d (expected 5)\n",
           board_is_fixed(&sb, 0, 0), board_get_value(&sb, 0, 0));
    printf("Cell (0, 2) empty? %d (expected 1), fixed? %d (expected 0)\n",
           board_is_empty(&sb, 0, 2), board_is_fixed(&sb, 0, 2));
    printf("Out-of-bounds get (-1, 0)? %d (expected -1)\n", board_get_value(&sb, -1, 0));
    printf("Out-of-bounds is_fixed (9, 0)? %d (expected 0)\n", board_is_fixed(&sb, 9, 0));
    printf("Out-of-bounds is_empty (0, 9)? %d (expected 0)\n", board_is_empty(&sb, 0, 9));

    printf("Set fixed cell (0, 0) to 2? %d (expected 0)\n",
           board_set_value(&sb, 0, 0, 2));
    printf("Set invalid value 10 at (0, 2)? %d (expected 0)\n",
           board_set_value(&sb, 0, 2, 10));
    printf("Set out-of-bounds (-1, 2) to 4? %d (expected 0)\n",
           board_set_value(&sb, -1, 2, 4));
    printf("Set empty cell (0, 2) to 4? %d (expected 1), val? %d (expected 4)\n",
           board_set_value(&sb, 0, 2, 4), board_get_value(&sb, 0, 2));
    printf("Clear cell (0, 2) with 0? %d (expected 1), val? %d (expected 0)\n",
           board_set_value(&sb, 0, 2, 0), board_get_value(&sb, 0, 2));
    printf("Empty count after reset check? %d (expected 51)\n",
           board_count_empty(&sb));

    board_set_value(&sb, 0, 2, 4);
    board_reset(&sb);
    board_reset(NULL); /* NULL safety check */
    printf("Cell (0, 2) after reset empty? %d (expected 1), count? %d (expected 51)\n",
           board_is_empty(&sb, 0, 2), board_count_empty(&sb));

    int copied_current[BOARD_SIZE][BOARD_SIZE];
    board_copy_current(&sb, copied_current);
    board_copy_current(NULL, copied_current);
    printf("Copied current (0, 0)? %d (expected 5), ptr non-null? %d (expected 1)\n",
           copied_current[0][0], board_get_current(&sb) != NULL);

    printf("Board load_with_solution? %d (expected 1)\n",
           board_load_with_solution(&sb, board, solution));
    int bad_solution[9][9];
    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++) {
            bad_solution[r][c] = solution[r][c];
        }
    }
    bad_solution[0][0] = 9; /* conflicts with given 5 at (0, 0) */
    printf("Board load_with_solution conflict? %d (expected 0)\n",
           board_load_with_solution(&sb, board, bad_solution));

    int copied_solution[BOARD_SIZE][BOARD_SIZE];
    board_copy_solution(&sb, copied_solution);
    board_copy_solution(NULL, copied_solution);
    printf("Copied solution (0, 2)? %d (expected 4)\n", copied_solution[0][2]);

    printf("Load random EASY? %d (expected 1)\n", board_load_random(&sb, BOARD_EASY));
    printf("Load random MEDIUM? %d (expected 1)\n", board_load_random(&sb, BOARD_MEDIUM));
    printf("Load random HARD? %d (expected 1)\n", board_load_random(&sb, BOARD_HARD));
    printf("Load random invalid difficulty? %d (expected 0)\n",
           board_load_random(&sb, (BoardDifficulty)99));

    /* ================= Solver cases ================= */
    int solver_grid[SIZE][SIZE];
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            solver_grid[r][c] = board[r][c];
        }
    }

    int hint_r = -1, hint_c = -1, hint_val = -1;
    printf("get_hint? %d (expected 1) -> (%d, %d) = %d\n",
           get_hint(solver_grid, &hint_r, &hint_c, &hint_val),
           hint_r, hint_c, hint_val);

    /* Hint on already-solved board should return 0 (no empty cells) */
    printf("get_hint on solved board? %d (expected 0)\n",
           get_hint(solved_board, &hint_r, &hint_c, &hint_val));

    int orig_hint_r = -1, orig_hint_c = -1, orig_hint_val = -1;
    printf("get_hint_from_original? %d (expected 1) -> (%d, %d) = %d\n",
           get_hint_from_original(board, solver_grid, &orig_hint_r, &orig_hint_c, &orig_hint_val),
           orig_hint_r, orig_hint_c, orig_hint_val);
    printf("get_hint_from_original NULL ptr? %d (expected 0)\n",
           get_hint_from_original(board, solver_grid, NULL, &orig_hint_c, &orig_hint_val));

    int puzzle_result[SIZE][SIZE];
    printf("solve_puzzle? %d (expected 1), complete? %d (expected 1)\n",
           solve_puzzle(board, puzzle_result), is_puzzle_complete(puzzle_result));
    printf("solve_puzzle conflicting givens? %d (expected 0)\n",
           solve_puzzle(dup_board, puzzle_result));

    printf("solve_board? %d (expected 1), complete? %d (expected 1)\n",
           solve_board(solver_grid), is_puzzle_complete(solver_grid));

    return 0;
}