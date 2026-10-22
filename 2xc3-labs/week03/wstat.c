
/*
 * This program is made by Khuban Fatima, fatimk9, 400651458, for Lab Week 03, of SFWRENG 2XC3. 
 * It reads the output of wc from keyboard/user and calculates the average line length, excluding the newline characters.
 * It is run by executing this command "wc [file_name or user input from the keyboard] | ./wstat"
 */

#include <stdio.h>
#include <stdlib.h>
/**/
int main()
{
    double lines;
    double words;
    double characters;
    double avg;

    int result = scanf("%lf %lf %lf", &lines, &words, &characters); //scan the output given by wc command (total # of lines, total words, total characters)

    if (result != 3) //only 3 inputs acceptable 
    {
        fprintf(stderr, "Bad Value\n");
        return EXIT_FAILURE;
    }
    
    if (lines <= 0) //error if no lines to read from
    {
        fprintf(stderr, "Bad Value\n");
        return EXIT_FAILURE;
    }
    
    avg=(characters/lines)-1; //calculates avg length of a line in the input by subtracting 1 as every line has a \n character
    
    printf("%.1f\n", avg);
    return EXIT_SUCCESS;
}
