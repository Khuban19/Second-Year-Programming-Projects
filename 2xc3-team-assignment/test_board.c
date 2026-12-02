
#include <assert.h>
#include <stdio.h>
#include "board.h"

int main(void)
{
    SudokuBoard board;

    /* Test 1: Initialize board */
    board_init(&board);

    assert(board_count_empty(&board) == 81);

    printf("Test 1 passed: Board initialization\n");

    /* Test 2: Load a Sudoku puzzle */
    const int puzzle[9][9] = {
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

    assert(board_load(&board, puzzle));

    printf("Test 2 passed: Puzzle loading\n");

    /* Test 3: Check original numbers */
    assert(board_get_value(&board, 0, 0) == 5);
    assert(board_is_fixed(&board, 0, 0));

    printf("Test 3 passed: Original numbers stored\n");

    /* Test 4: Update an empty cell */
    assert(board_set_value(&board, 0, 2, 4));
    assert(board_get_value(&board, 0, 2) == 4);

    printf("Test 4 passed: Updating a cell\n");

    /* Test 5: Prevent changing original numbers */
    assert(!board_set_value(&board, 0, 0, 9));
    assert(board_get_value(&board, 0, 0) == 5);

    printf("Test 5 passed: Fixed cells protected\n");

    /* Test 6: Remove a user-entered number */
    assert(board_set_value(&board, 0, 2, 0));
    assert(board_is_empty(&board, 0, 2));

    printf("Test 6 passed: Removing a number\n");

    /* Test 7: Count empty cells */
    assert(board_count_empty(&board) == 51);

    printf("Test 7 passed: Counting empty cells\n");

    /* Test 8: Reset the board */
    assert(board_set_value(&board, 0, 2, 4));

    board_reset(&board);

    assert(board_get_value(&board, 0, 2) == 0);
    assert(board_get_value(&board, 0, 0) == 5);

    printf("Test 8 passed: Reset functionality\n");

    /* Test 9: Access current board */
    const int (*current)[BOARD_SIZE] = board_get_current(&board);

    assert(current != NULL);
    assert(current[0][0] == 5);

    printf("Test 9 passed: Board access\n");

    printf("\nAll board management tests passed!\n");

    return 0;
}

