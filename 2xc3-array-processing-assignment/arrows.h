//made by Khuban Fatima for Assignment 04 SFWRENG 2XC3

#define arrows_h
#include <stdio.h>

/* Reads a puzzle from `file` (or stdin), sets `rows` and `cols`, and returns
 * a dynamically allocated char buffer (castable to char (*)[cols]) or NULL
 * on error. */
char *read_puzzle(FILE *file, int *rows, int *cols);

/* Allocates and returns a copy of a `rows` x `cols` puzzle board, or NULL
 * on allocation failure. */
char *copy_puzzle(const char *board, int rows, int cols);

/* Clears unblocked arrows (to '.') until no more can be cleared, then marks
 * remaining blocked arrows with 'X'. */
void solve_puzzle(char *board, int rows, int cols);

/* Prints a `rows` x `cols` puzzle board line-by-line to `file`. */
void print_puzzle(FILE *file, const char *board, int rows, int cols);

