/*A top-level call to hailstone(n) should start a recursive process that outputs the hailstone
sequence for n, stopping when it reaches the number 1. The sequence should be sent to standard
output on a single line ending with a carriage return.
Write the hailstone function and test it by calling it from the main method. What happens if you
send zero or a negative parameter? Add something to your function to handle these cases.
(Don’t forget to add, commit, and push all.c, .h, .txt,.gcov, and make files when you’re done!)*/

// Made by Khuban Fatima, 400651458, fatimk9 for Labs SFWRENG 2XC3



#include<stdio.h>

long hailstone(long);
//this main function is used to test out the functionality of hailstone recursive function.
void main (void)
{
    printf("21:  "); hailstone(21);
    printf(" 5:  "); hailstone(5);
    printf(" 2:  "); hailstone(2);
    printf(" 3:  "); hailstone(3);
    printf(" 0:  "); hailstone(0);
    printf("-8:  "); hailstone(-8);
    printf("-1:  "); hailstone(-1);
}
//generates a hailstone sequence recursively till the number n reaches 1. Takes n as parameter and returns the hailstone sequence/function for next n.
long hailstone(long n) //with recursion
{
    if (n>1) //all positive integers > 1
    {
        printf("%ld ", n);
        if (n%2 == 0) //even
        {
            return hailstone(n/2);
        }
        else //odd
        {
            return hailstone(3*n + 1);
        }
    }
    else if (n<=0)  //error cases: 0 and negatives
    {
        printf("Invalid Number! Cannot generate the hailstone sequence for non-positive integers!\n");
    }
    else if (n==1) //stop case
    {
        printf("1 \r\n");
    }
}