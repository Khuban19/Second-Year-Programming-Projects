#include <stdio.h>
#include "validation.h"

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
    printf("Can put 7 at (0, 2) [valid rule, wrong solution]? %d (expected 0)\n",
           is_valid_move(board, solution, 0, 2, 7));
    printf("Can put 5 at (0, 2) [row/solution mismatch]? %d (expected 0)\n",
           is_valid_move(board, solution, 0, 2, 5));

    printf("Unfinished puzzle complete? %d (expected 0)\n",
           is_puzzle_complete(board));
    printf("Solved puzzle complete? %d (expected 1)\n",
           is_puzzle_complete(solved_board));

    return 0;
}