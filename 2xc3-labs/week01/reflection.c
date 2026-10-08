#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
void print_del(char *word, double delay_time);
void main()
{
    puts("\x1b[35mStudent Information Line-by-Line without Functions");
    printf("\x1b[mName:\t\t\tKhuban Fatima\n");
    sleep(2);
    fflush(stdout);
    printf("Student Number:\t\t400651458\n");
    fflush(stdout);
    sleep(2);
    printf("Course:\t\t\tSFWRENG 2XC3\n");
    fflush(stdout);

    sleep(2);

    puts("\n\t\x1b[35m\"\x1b[36mStudent Information using Functions\x1b[35m\"");
    printf("\x1b[35m|-----------------------------------------------|\n");
    char *name= "Khuban Fatima";
    char *std_num="400651458";
    char *course="SFWRENG 2XC3";
    //printf("Name:\t%s\nStudent Number:\t%s\nCourse Name:\t%s\n",name, std_num, course);
    print_del("| \x1b[mName:\t\t\t\t",1.5);
    print_del(name, 1);
    printf("\t\x1b[35m|\n");
    print_del("| \x1b[mStudent Number:\t\t", 1.5);
    print_del(std_num, 1);
    printf("\t\x1b[35m|\n");
    print_del("| \x1b[mCourse:\t\t\t", 1.5);
    print_del(course, 1);
    printf("\t\x1b[35m|\n|-----------------------------------------------|\n\n\x1b[m");


}
void print_del(char *word, double delay_time)
{
    printf("%s", word);
    sleep(delay_time);
    fflush(stdout);
}