/*The function ispalindrome(long n) returns a value to indicate whether n is a palindrome. It does not process any strings. 
Instead, it processes the number recursively and returns true or false once it has determined the answer. 
It might not be possible to do this without a recursive helper function. See the note in the previous section about processing digits

 Made by Khuban Fatima (400651458) for Assignment 03 C Basics for SFWRENG 2XC3.
 */
#include "is_palindrome.h"        
   

//plaindrome_check is a helper function that takes a number n and a divisor as parameters and returns 1 for palindrome and 0 for not palindrome. It is recursive so it calls itself within function
static int palindrome_check(long n, long divisor)  //helper function
{
    long first_dig;
    long last_dig;                           

    if (divisor < 10) //if divisor < 10 so only 1 digit num, automatically palindrome
    {
        return true;
    }
    first_dig = n / divisor; 
    last_dig = n % 10;

    if (first_dig < 0) // absolute value for negative numbers
    {    
        first_dig = -first_dig;
    }
    if (last_dig < 0) //absolute value for negative numbers
    {
        last_dig = -last_dig;
    }
    if (first_dig != last_dig) //if no match, then no palindrome
    {
        return false;
    }
    n = (n % divisor) / 10; //remove first and last digit to compares middle digits
    divisor = divisor / 100;

    return palindrome_check(n, divisor);
}
//The function ispalindrome(long n) returns a value to indicate whether n is a palindrome. It does not process any strings. 
//Instead, it processes the number recursively and returns true or false once it has determined the answer. 
int ispalindrome(long n)
{
    long divisor = 1;

    while (n / divisor >= 10 || n / divisor <= -10)
    {
        divisor = divisor * 10;
    }
    return palindrome_check(n, divisor);
}