
// Made by Khuban Fatima, 400651458, fatimk9 for Labs SFWRENG 2XC3

/*
digits function should examine each decimal digit of n (a long), then return the int sum of all the digits in n. 
A side-effect of this function call is that when it is complete, the int variables max and min in the main function
will contain the maximum and minimum digit values from n.
You can strip the rightmost digit from an integer using digit = n % 10, then remove the rightmost digit with n = n / 10. 
You can put those statements in a loop and stop when you get to 0. Inside that loop, you can sum and track the minimum and maximum digits.
*/

int digits(long n, int *max, int *min)  //added stub
{
    int sum=0;
    *max = -1; *min = 10; //asigns values for comparision of single-digts (0-9)
    if (n<0)
        n=-n;
    if (n>=0 && n<10)
    {
        *max=n; 
        *min=n;
    }
    while(n != 0)
    {
        int digit= n%10; 
        if (digit > *max) //if digit > max then update max
        {
            *max=digit;
        }
        if (digit < *min) //if digit < min, update min
        {
            *min = digit;
        }
        sum+=digit; //add digits
        n=n/10; //remove rightmost digit, to check for the entire n
    }
    return sum;
}