//made by Khuban Fatima for Assignment 04 SFWRENG 2XC3

#include "arrows.h"
#include <stdlib.h>

int main(int argc, char **argv) 
{
    /* Enforce usage: arrows [FILE] */
    if (argc > 2) 
    {
        fprintf(stderr, "Usage: arrows [FILE]\n");
        return EXIT_FAILURE;
    }

    FILE *file = stdin;
    int opened = 0;

    /* Open the input file if provided; otherwise read from standard input. */
    if (argc == 2) 
    {
        file = fopen(argv[1], "r");
        if (!file) 
        {
            fprintf(stderr, "Error: cannot open file %s\n", argv[1]);
            return EXIT_FAILURE;
        }
        opened = 1;
    }

    int rows = 0;
    int cols = 0;
    char *original = read_puzzle(file, &rows, &cols);
    if (opened) 
    {
        fclose(file);
    }
    if (!original) 
    {
        return EXIT_FAILURE;
    }

    /* Keep `original` intact for echoing and solve on a separate copy. */
    char *solved = copy_puzzle(original, rows, cols);
    if (!solved) 
    {
        free(original);
        return EXIT_FAILURE;
    }

    solve_puzzle(solved, rows, cols);
    print_puzzle(stdout, original, rows, cols);
    print_puzzle(stdout, solved, rows, cols);

    /* Free all heap allocations before exiting. */
    free(solved);
    free(original);
    return EXIT_SUCCESS;
}