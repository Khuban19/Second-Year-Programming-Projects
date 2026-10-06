/*Khuban Fatima, 400651458, fatimk9, 27 September, 2026

This file created as part of Assignment 1 for SFWRENG 2XC3 is designed to greet users based on the flag and the arguments they provide. -w flag indicates "World" while -n indicates "Name" where "Name" can only have speicfic cominations like "First_Name", "First_Name Last_Name" or "Title First_Name Last_Name". The user can enter flag --help for more information*/

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int main(int argc, char *argv[]) //
{ //[argv[0] or argc=1 is null], [argv[1] or argc=2 is the tag], [argv[2] or argc=3 is the title or the first name, argv[3] or argc=4 is the first anem or last name] and [argv[4] or argc=5 is the last name]
	char *titles[]={"Mr.", "Mrs.", "Ms.", "Miss", "Dr.", "Prof.", "Rev.", "Lt.Gen.", "Maj.", "Gen.", "CEO", "MD.", "ED.", "Dir.", "P.Eng.", "Engg.", "King", "Queen", "Duke", "Duchess", "Earl", "Count", "Countess", "Baron", "Baroness" };  //list of acceptible titles
	char *error="\033[1;31mUsage: gr [-w] [-n <first>] [-n <first> <last>] [-n <title> <first> <last>]\n Try 'gr --help' for more information"; //general error statement for all types of errors (printed in red)
	char *help_st="Usage: gr [flag] [name (if applicable)]\nA simple program to say hello. It prints a default greeting or greets a specific name based on the flags you provide.\nOptions:\n [-w]\t\tPrint a standard \"Hello, World!\" greeting.\n [-n <first name>]\n\t or\n [-n <first name> <last name>]\n\t or\n [-n <title> <first name> <last name>]\n\t\tGreet the specified NAME (e.g., gr -n Alice prints \"Hello Alice.\").\n [--help]\tDisplay this help menu and exit.\nExamples:\n  gr -w\t\t\t\tOutputs: Hello World!\n  gr -n Alice Wayne\t\tOutputs: Hello Alice.\n  gr -n Dr. Alice Wayne\t\tOutputs: Hello Dr. Wayne.\n";
	int count = 0;

	if (argc < 2) //prints error if there is no flag or argument.
	{
		printf("%s\n", error);
		return EXIT_FAILURE;
	}
	else if (strcmp(argv[1], "--help") == 0) //prints help statement when user gives flag --help
	{
		printf("%s\n", help_st);
		return EXIT_SUCCESS;
	}
	else if (strcmp(argv[1], "-w") == 0) //prints "Hello World!" when flag is -w, but prints error statement if user gives additional arguments after the -w flag
	{
		if (argc > 2) //checks if arguments after flag
		{
			printf("%s\n", error); //prints error
			return EXIT_FAILURE;
		}
		else
		{
			printf("Hello World!\n"); //prints "Hello World!"
			return EXIT_SUCCESS;
		}
	}
	else if (strcmp(argv[1], "-n") == 0) //prints "Hello <name>" when user gives -n flag
	{
		if (argc == 2) //prints error when no arguments after -n flag
		{
			printf("%s\n", error);
			return EXIT_FAILURE;
		}
		else if ((argc == 3) || (argc == 4)) //prints "Hello <first name>" if first name or first and last name is given but prints error if title is given
		{
			for (int j=0; j<25; j++) //checks to see if title is given by running through the length of 'titles' array
			{
				if (strcmp(argv[2], titles[j])== 0) //compares strings; strcmp returns 0 if match found
				{
					printf("%s\n", error); //prints error
					break; //breaks loop to exit program
					return EXIT_FAILURE;
				}
			}
			printf("Hello %s.\n", argv[2]); //prints "Hello <name>"
			return EXIT_SUCCESS;
		}
		else if (argc == 5) //prints "Hello <title> <last name> if title, and first and last name are given"
		{
			for (int i=0; i<25; i++) //runs the entire length of the titles string (25 titles)
			{
				if (strcmp(argv[2], titles[i]) == 0) //checks if argument given matches any string in the 'title' array
				{
					count++;
					printf("Hello %s %s.\n", argv[2], argv[4]); //prints title and last name if match found
				}
			}
			if (count==0)
			{
				printf("%s\n", error);
			}
		}
		else //gives error statement in any other case with flag -n, for eg. if middle names given etc.
		{
			printf("%s\n", error);
			return EXIT_FAILURE;
		}
	}
	else //prints error statement in any other case
	{
		printf("%s\n", error);
		return EXIT_FAILURE;
	}
}