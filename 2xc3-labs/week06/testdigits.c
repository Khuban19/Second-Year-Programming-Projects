// Made by Khuban Fatima, 400651458, fatimk9 for Labs SFWRENG 2XC3

 #include <stdio.h>
#include <stdlib.h>
#include "digits.h"

/*The main function contains a single test case. When this test case passes, that’s evidence that
you’re on the right track. With copy and paste, you can add more test cases to make sure it works
for other values as well.*/


/* Main function. Runs test cases for the digits function.
 * Exits with failure code on first test case fail.
 * Otherwise exits with success.
 */
int main() {
    int min, max, sum;
    long n;

    n = 1234;
    sum = digits(n, &max, &min);
    printf("%ld: sum %d, min %d, max %d\n", n, sum, min, max);
    if (max == 4 && min == 1 && sum == 10) {
        puts("success");
    } else {
        puts("failure");
        return EXIT_FAILURE;
    }
    n = 152918;
    sum = digits(n, &max, &min);
    printf("%ld: sum %d, min %d, max %d\n", n, sum, min, max);
    if (max == 9 && min == 1 && sum == 26) {
        puts("success");
    } else {
        puts("failure");
        return EXIT_FAILURE;
    }
    n = 0;
    sum = digits(n, &max, &min);
    printf("%ld: sum %d, min %d, max %d\n", n, sum, min, max);
    if (max == 0 && min == 0 && sum == 0) {
        puts("success");
    } else {
        puts("failure");
        return EXIT_FAILURE;
    }
    n = 5910;
    sum = digits(n, &max, &min);
    printf("%ld: sum %d, min %d, max %d\n", n, sum, min, max);
    if (max == 9 && min == 0 && sum == 15) {
        puts("success");
    } else {
        puts("failure");
        return EXIT_FAILURE;
    }
    n = 1;
    sum = digits(n, &max, &min);
    printf("%ld: sum %d, min %d, max %d\n", n, sum, min, max);
    if (max == 1 && min == 1 && sum == 1) {
        puts("success");
    } else {
        puts("failure");
        return EXIT_FAILURE;
    }
    n = -6738;
    sum = digits(n, &max, &min);
    printf("%ld: sum %d, min %d, max %d\n", n, sum, min, max);
    if (max == 8 && min == 3 && sum == 24) {
        puts("success");
    } else {
        puts("failure");
        return EXIT_FAILURE;
    }
    
    return EXIT_SUCCESS;
}