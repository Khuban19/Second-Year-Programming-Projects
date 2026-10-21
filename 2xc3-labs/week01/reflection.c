#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>

/*This program is made by Khuban Fatima, fatimk9 for Lab Week 1 of SFWRENG 2XC3. It is used to display the creator's student information and answers to some reflection questions related to the SFWRENG 2XC3 Course.*/


void print_del(char *word, double delay_time);
void q_and_a(char *question, char *answer);

/*It is used to display student information (both without functions and with functions) as well as some reflection questions and answers to them.*/
void main()
{	//student information without functions
    puts("\x1b[35mStudent Information Line-by-Line without Functions"); //prints in magenta color
    printf("\x1b[mName:\t\t\tKhuban Fatima\n"); //prints in default color
    sleep(1); //delays output for 2 seconds
    fflush(stdout); //flushes out output immediately
    printf("Student Number:\t\t400651458\n");
    fflush(stdout);
    sleep(1);
    printf("Course:\t\t\tSFWRENG 2XC3\n");
    fflush(stdout);

    sleep(2); 
	//student information with functions
    puts("\n\t\x1b[35m\"\x1b[36mStudent Information using Functions\x1b[35m\"");
    printf("\x1b[35m|-----------------------------------------------|\n");
    char *name= "Khuban Fatima";
    char *std_num="400651458";
    char *course="SFWRENG 2XC3";

    print_del("| \x1b[mName:\t\t\t\t",1.5); //prints with delay/sleep
    print_del(name, 1);
    printf("\t\x1b[35m|\n");
    print_del("| \x1b[mStudent Number:\t\t", 1.5);
    print_del(std_num, 1);
    printf("\t\x1b[35m|\n");
    print_del("| \x1b[mCourse:\t\t\t", 1.5);
    print_del(course, 1);
    printf("\t\x1b[35m|\n|-----------------------------------------------|\n\n\x1b[m");


    puts("\x1b[35mQuestions and Answers:"); //Answers to Q3 questions
    q_and_a("What do you think is the most useful thing you've learned so far in this course?","One of the most important things I have learnt so far in this course is how to use GitHub and how to structure projects professionally.\n"); //Q1 and A1
    q_and_a("Is there anything you've learned so far that you do not think is useful? If so, explain why.", "No, I think everything I have learnt so far will be useful for me one way or another.\n"); //Q2 and A2
    q_and_a("What are the advantages and disadvantages of using vim for coding?","The advantages of using Vim can include its wide availability and accessibility as an editor, since it's already installed on WSL, and that it has some handy commands we can use like u for undo and :w for save, etc. It also relies on just keyboard input. The disadvantages can be due to our inexperience with the editor since the conventional copy, paste and undo shortcuts don't work in Vim, and it requires its users to remember commands. It is also a textual interface with no interactive icons like VS Code, so I think it can take users a lot of practice to appreciate the editor.\n"); //Q3 and A3
    q_and_a("What are the advantages and disadvantages of using VS Code for coding?","The advantages of using VS Code are that VS Code allows code to be edited, compiled, debugged and executed, and we can see the output using its terminal, which is connected to WSL in our case. It also has interactive buttons and options, so most of the commands for working with VS Code don't have to be memorized. It also has options for installing extensions according to our requirements. The disadvantages of using VS Code are that it does not offer the simple, minimalistic interface that Vim does, and it also uses up more storage and memory.\n\n"); //Q4 and A4
}
void print_del(char *word, double delay_time)
{ /*It displays a word, sentence, or paragraph with a delay of seconds specified by the user. It takes the String variable word as a parameter, along with the delay_time in seconds*/
    printf("%s", word);
    sleep(delay_time);
    fflush(stdout);
}

void q_and_a(char *question, char *answer)
{/*It takes a set of question and answer. It takes both the strings question and answer as parameters, and displays them using the print_del function with appropriate formatting*/
    print_del("\n\x1b[36mQuestion:\n\x1b[m", 0.1);
    print_del(question,0.5);
    print_del("\n\x1b[36mAnswer:\n\x1b[m", 4);
    print_del(answer,1);
}
