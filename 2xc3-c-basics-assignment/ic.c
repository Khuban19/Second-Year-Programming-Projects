/*The main function job just calls other functions to read the command line options and perform the conversion tasks, then report the results.

 Made by Khuban Fatima (400651458) for Assignment 03 C Basics for SFWRENG 2XC3.
*/
#include <stdio.h>
#include "arguments.h"
#include "is_good.h"
#include "is_palindrome.h"
          

//it checks whether a number is palindrome or good, based on checking mode.
static int check_num(long n, int palindrome) 
{
    if (palindrome) //if palindrome = true, launch ispalindrome()
        return ispalindrome(n);
    else //else launch isgood()
        return isgood(n);                                                       
}   


//Processes all integers in the range and only prints the integers that satisfy the condition.
static void process_range(long start, long finish, int palindrome)
{
    long n;
    for (n = start; n <= finish; n++) //loop to check from start to the end of range
    {
        if (check_num(n, palindrome)) //if palindrome then print, else if good then print, otherwise don't
            printf("%ld\n", n);
    } 
}


//Reads numbers from standard input until EOF. Prints each integer and if it passes check or not (Y/N)
static int process_input(int palindrome)
{
    long n;
    int input_status;
    int result;
    input_status = 0;
    while (input_status != EOF)
    {
        input_status = scanf("%ld", &n); // Read input until EOF (Ctrl + D).
        if (input_status == EOF)
            break;
        if (input_status != 1) // Check if the input is a valid integer.
        {
            fprintf(stderr, "Input Error: Possibly caused by non-integer.\n");
            return 1;
        }
        if (palindrome) // If palindrome is true, launch ispalindrome().
            result = ispalindrome(n);
        else
            result = isgood(n); // Otherwise, launch isgood().
        if (result) // Print Y if the integer passes the check.
            printf("%ld: Y\n", n);
        else
            printf("%ld: N\n", n); // Print N if it does not pass.
    }
    return 0;
}

/* Main function coordinates argument processing and integer checking. */
int main(int argc, char *argv[])
{
    int palindrome, range_mode, status;
    long start, finish;

    /* Read and validate the command-line arguments. */
    status = read_arguments(argc, argv, &palindrome,
                            &range_mode, &start, &finish);

    /* Exit successfully if the help information was requested. */
    if (status == 2)
        return 0;

    /* Exit with an error status if the arguments are invalid. */
    if (status != 0)
        return 1;

    /* Process the specified range or read integers from standard input. */
    if (range_mode)
        process_range(start, finish, palindrome);
    else
        return process_input(palindrome);

    /* Return 0 to indicate successful execution. */
    return 0;
}