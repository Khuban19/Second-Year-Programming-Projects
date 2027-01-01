
/*
 * Program made by Khuban Fatima, 400651458, fatimk9 for Lab Week 03 of SFWRENG 2XC3 Course. This program models the doubler.c code and is used to read input (either from user/keyboard or a file) and print the output one word per line.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/*The main function takes no parameters and returns integers 0 if exi_success and non-zero number like 1 for exit_failure. The main function reads input using scanf from user and outputs the input one word per line*/
int main()
{
    char word[1000];

    while (true)
    {
        int result = scanf("%999s", word); //Reads strings from stdin library (takes keyboard or file input)
        if (result == 0) //Writes to stderr if an input error.
        {
            fprintf(stderr, "Bad Value\n"); 
            return EXIT_FAILURE;
        }
        if (result == EOF) //EOF is when user presses Ctrl+D
            break;

        printf("%s\n", word); //prints one word per line
    }

    return EXIT_SUCCESS;
}

