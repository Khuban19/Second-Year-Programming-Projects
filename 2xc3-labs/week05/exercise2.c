/*Write a program called exercise2.c that uses a do loop to get dates from the user, as shown below.
When the user enters “0/0/0”, the program terminates and reports the earliest date that was
entered. If no dates were entered, it should output “no dates entered”. Do not use a break
statement.
Enter a date (mm/dd/yyyy): 3/6/2008
Enter a date (mm/dd/yyyy): 5/17/ 1987
Enter a date (mm/dd/yyyy): 6 /3/1987
Enter a date (mm/dd/yyyy): 0/0/0
The earliest valid date is 5/17/1987.
Note that you can put the / formatting characters into a scanf statement:
scanf("%d /%d /%d", &a, &b, &c);  Spacing is critical! See p. 45 of K.N. King.
Extra Challenge: If the month or day is outside the usual range (1 to 31 for days, 1 to 12 for
months), the date should be rejected.
*/

// Made by Khuban Fatima, 400651458, fatimk9 for Labs SFWRENG 2XC3

#include<stdio.h>
#include<stdlib.h>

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
        printf("\nThe earliest valid date is %d/%d/%d\n", month, day, year);
    }
    else
    {
        if (valid_count == 0)
        { 
            printf("\nNo dates entered!\n");
        }
    }
}
