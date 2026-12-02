#include <stdio.h>
#include "validation.h"


int main() 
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
    printf("%s", &HELP_VALIDATION);
    printf("Board valid? %d\n", is_board_valid(board));
    printf("Can put 4 at (0, 2)? %d\n", is_valid_move(board, 0, 2, 4));
    printf("Can put 5 at (0, 2)? %d\n", is_valid_move(board, 0, 2, 5));
    printf("Puzzle complete? %d\n", is_puzzle_complete(board));

    return 0;
}


