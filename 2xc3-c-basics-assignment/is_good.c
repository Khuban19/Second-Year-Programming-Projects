/*Function isgood(long n) returns a value to indicate whether n is a good number. It processes the number recursively and return an appropriate value once it has
 determined the answer. It uses a single function with no global variables or helper functions. To process the digits of a decimal number one at a time, it uses the integer division operators.
 For example, 253 % 10 = 3, which is the rightmost base 10 digit. Then 253 / 10 = 25 effectively shifts the digits one position to the right


 Made by Khuban Fatima (400651458) for Assignment 03 C Basics for SFWRENG 2XC3.
 */
     

// starts with even, then alternates to prime numbers. The format: even, prime, even, prime,.....

#include "is_good.h"      

int isgood(long n)
{      
    long temp = n;                                   
    long digit;
    int count = 0;                

    do //counts the number of digits in n
    {
        temp = temp / 10;
        count++;
    }
    while (temp != 0); 

    digit = n % 10; //right-most digit

    if (digit < 0) //absolute values
        digit = -digit;

    if (count % 2 == 0) //if even count
    {
        if (digit != 2 && digit != 3 && digit != 5 && digit != 7) //if not single-digit prime number
            return 0; // not a good num
    }
    else //odd count; starting from first (leftmost) digit
    {
        if (digit % 2 != 0) //if digit is not even
            return 0; //not a good num
    }

    if (n / 10 == 0) //if number is single-digit
        return 1; //good num

    return isgood(n / 10);
}