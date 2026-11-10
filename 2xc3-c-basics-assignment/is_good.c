/*Create the function isgood(long n) that returns a value to indicate whether n is a good number. This
function should process the number recursively and return an appropriate value once it has
determined the answer. For full marks, you should do this using a single function with no global
variables or helper functions. If you can’t figure out a way to do that, you can make isgood a public
wrapper function that calls a private recursive helper function and/or other functions, but you
should still only use a single recursive function.
To process the digits of a decimal number one at a time, you can use the integer division operators.
For example, 253 % 10 = 3, which is the rightmost base 10 digit. Then 253 / 10 = 25 effectively shifts
the digits one position to the right*/

// starts with even, then alternates

#include "is_good.h"

int isgood(long n)
{
    int temp=n;
    int count=0;
    bool is_prime=true;
    bool isgood=false;
    do
    {
        if(temp/10 == 0)
        {
            temp = temp % 10;
            //code for checking goes here
            if (temp % 2 == 0 && count % 2 == 0)
            {
                //even
                return(1); //success, good num
            }
            else
            { 
                if(count % 2 != 0)
                {
                    //prime
                    if(temp == 1 || temp == 0)
                    {
                        //not prime or composite. not a good num
                        is_prime=false;
                    }
                    else if(temp >1)
                    {
                        for(int i=2; i<temp;i++)
                        {
                            if(temp % i == 0) //if not a prime num
                            {
                                is_prime=false;
                                // not a good num
                            }
                        }
                    }
                    if (is_prime)
                        return(1);
                    else
                        return(0);
                }
            }

        }
        else
        {
            temp = temp / 10;
            count++;
        }
    }
    while(temp!=0);
}