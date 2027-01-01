/*the read_arguments function is used for interpreting the command line options and arguments. It uses pointer parameters and/or a single value return value to communicate
information back to the main function

 Made by Khuban Fatima (400651458) for Assignment 03 C Basics for SFWRENG 2XC3.

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arguments.h"                   

#define USAGE "Usage: ic [-c p|g|P|G] [-s START] [-f FINISH]" //global usage string


/*This function reads arguments from CLI (Command Line Interface) and stores checking mode, range mode and start and finish values using pointer parameters*/
int read_arguments(int argc, char *argv[], int *palindrome, int *range_mode, long *start, long *finish)
{
    int has_start = 0;
    int has_finish = 0;
    int has_check = 0;                  

    *palindrome = 0;
    *range_mode = 0;
    *start = 0; 
    *finish = 0;

    for (int i=1; i<argc; i++)  //loop along entire length of arguments of ./ic
    {
        if (strcmp(argv[i], "--help") == 0) //--help
        {
            printf("%s\n\n", USAGE);
            printf("Options:\n");
            printf("  -c p|P    Check whether numbers are palindromes.\n  -c g|G    Check whether numbers are good integers (default).\n  -s START  Set the beginning of the range.\n  -f FINISH Set the end of the range.\n\nIf neither -s nor -f is provided, numbers are read from standard input.\nIf only one of -s or -f is provided, that value is checked by itself.\n");
            return 2; //help exit_success 
        }
        else if (strcmp(argv[i], "-c") == 0) //check flag
        {
            if (has_check || i + 1 >= argc) //Error if repeated -c option or missing checking mode.
            {
                fprintf(stderr, "%s\n", USAGE);
                return 1; //exit_failure
            }
            i++; //next argument
            has_check = 1;
            if (strcmp(argv[i], "p") == 0 || strcmp(argv[i], "P") == 0) //check flag for palindrome
                *palindrome = 1;
            else if (strcmp(argv[i], "g") == 0 || strcmp(argv[i], "G") == 0) //check flag for good
                *palindrome = 0;
            else
            {
                fprintf(stderr, "Error: -c option incorrect.\n"); //error
                fprintf(stderr, "%s\n", USAGE);
                return 1; //exit_failure
            }
        }
        else if (strcmp(argv[i], "-s") == 0) //start flag 
        {
            if (has_start || i + 1 >= argc || strcmp(argv[i + 1], "-c") == 0 || strcmp(argv[i + 1], "-s") == 0 || strcmp(argv[i + 1], "-f") == 0 || strcmp(argv[i + 1], "--help") == 0)   //Reject if repeated -s option, missing value, or another invalid option
            {
                fprintf(stderr, "%s\n", USAGE); //error
                return 1; //exit_failure
            }
            *start = atol(argv[i + 1]);  //Convert next argument to long int and store as starting value
            has_start = 1;
            i++; //next argument
        }
        else if (strcmp(argv[i], "-f") == 0) //finish flag
        {
            if (has_finish || i + 1 >= argc ||
                strcmp(argv[i + 1], "-c") == 0 || strcmp(argv[i + 1], "-s") == 0 || strcmp(argv[i + 1], "-f") == 0 || strcmp(argv[i + 1], "--help") == 0) //Reject if repeated -f option, missing value, or another invalid option
            {
                fprintf(stderr, "%s\n", USAGE); //error
                return 1; //exit_failure
            }
            *finish = atol(argv[i + 1]); //Convert next argument to long int and store as finishing value
            has_finish = 1;
            i++; // next argument
        }
        else
        {
            fprintf(stderr, "%s\n", USAGE); //error
            return 1; //exit_failure
        }
    }
    if (has_start || has_finish) //check if specified value or a range of values is validated
    {
        *range_mode = 1;
        if (!has_start) //only -f; check only finish value
            *start = *finish;
        if (!has_finish) //only -s; check only start value
            *finish = *start;
        if (*start > *finish) //valid range start<finish
        {
            fprintf(stderr, "Error: Bad range [%ld, %ld].\n", *start, *finish); //error
            fprintf(stderr, "%s\n", USAGE); 
            return 1; //exit_failure
        }
    }
    return 0; //exit_success
}