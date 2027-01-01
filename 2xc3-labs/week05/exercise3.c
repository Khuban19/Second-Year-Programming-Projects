/*Use a switch statement to output the date with the
name of the month, as shown below:
Enter a date (mm/dd/yyyy): 3/6/2008
Enter a date (mm/dd/yyyy): 5/17/ 1987
Enter a date (mm/dd/yyyy): 0/0/0
The earliest valid date is 17 May, 1987.
Extra Challenge: If you did the extra challenge in exercise 2, use a switch statement to refine the
date validity check (some months have 30 days, others have 31, February has 28 – don’t worry
about leap years).*/

// Made by Khuban Fatima, 400651458, fatimk9 for Labs SFWRENG 2XC3

#include<stdio.h>

void main (void)
{
    int day=32, month=14, year=10000000, d,m,y, valid_count=0;  //day, month & year have impossible initial values that immediately change upon comparision with first input.
    do
    {
        printf("Enter a date (mm/dd/yyyy) :  ");
        scanf("%d /%d /%d", &m, &d,&y); //takes input of day, moth and year all at once
        
        if (!(d==0 || m== 0 || y==0)) //checking for loop operations
        {
             if ((d > 31 || d < 1 || m >12 || m < 1)) //invalid entries
            {
                printf("Invalid date!! Please try again\n");
                continue; //new loop starts
            }
            valid_count++;
            if (y < year)  //if given year is less than the year given before
            {
                year = y; 
                month=m; 
                day=d;
            }
            else
            { 
                if(y == year)
                {
                    if(m < month) //if the month given is less than the month given earlier
                    {
                        month = m; 
                        day= d;
                    }
                    else
                    {
                        if (m == month)
                        {
                            if (d < day) //if day given is less than previously given day
                            {
                                day = d;
                            }
                        }
                    }
                }
            }
        } 
    }
    while (!(d==0 || m== 0 || y==0)); //exit loop when 0/0/0 entered
    if (valid_count > 0)
    {
        printf("\nThe earliest valid date is ");
        switch(month)
        {
            case (1): // if month == 1; so January
                printf("%d January, %d.\n", day, year); 
                break;
            case (2): // if month == 2; so February
                printf("%d February, %d.\n", day, year);
                break;
            case (3): // if month == 3; so March, and so on
                printf("%d March, %d.\n", day, year);
                break;
            case (4):
                printf("%d April, %d.\n", day, year);
                break;
            case (5):
                printf("%d May, %d.\n", day, year);
                break;
            case (6):
                printf("%d June, %d.\n", day, year);
                break;
            case (7):
                printf("%d July, %d.\n", day, year);
                break;
            case (8):
                printf("%d August, %d.\n", day, year);
                break;
            case (9):
                printf("%d September, %d.\n", day, year);
                break;
            case (10):
                printf("%d October, %d.\n", day, year);
                break;
            case (11):
                printf("%d November, %d.\n", day, year);
                break;
            case (12):
                printf("%d December, %d.\n", day, year);
                break;
        }
    }
    else
    {
        if (valid_count == 0) //when no valid input is recorded
        { 
            printf("\nNo dates entered!\n");
        }
    }
}