#include<stdio.h>
#include<stdlib.h>

/*Write a program called exercise1.c that asks the user to input the number of days in the current
month, then the first day of the week for that month (Monday through Sunday), then uses a for loop
to print a nicely formatted calendar to standard out.
How many days this month? 28
What’s the starting day (1=Monday, 7=Sunday)? 3
 M  T  W  T  F  S  S
       1  2  3  4  5
 6  7  8  9 10 11 12
13 14 15 16 17 18 19
20 21 22 23 24 25 26
27 28
*/

// Made by Khuban Fatima, 400651458, fatimk9 for Labs SFWRENG 2XC3

void main(void)
{
	int day=0, start_day=0;
	printf("How many days this month?\t");
	scanf("%d",&day);
	printf("What's the starting day (1 = Monday,..., 7 = Sunday)\t");
	scanf("%d",&start_day);
	printf("\n   M   T   W   T   F   S   S\n");
	for (int space=1;space<start_day;space++)  // loop to format spaces before the start day
	{
		printf("    ");
	}
	for (int i=1; i<=day; i++) //loop to print calendar
	{
		printf("%4d", i); //integer with spaces

		if((i + start_day - 1) % 7 == 0)
		{
			printf("\n"); 
		}
	}
	printf("\n");
}




