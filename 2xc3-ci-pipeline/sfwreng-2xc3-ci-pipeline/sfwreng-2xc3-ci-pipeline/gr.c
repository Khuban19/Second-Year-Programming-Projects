/*Khuban Fatima, 400651458, fatimk9, 27 September, 2026
*
*This file created as part of Assignment 1 for SFWRENG 2XC3 is designed to greet users based on the flag and the arguments they provide. -w flag indicates "World" while -n indicates "Name" where "Name" can only have speicfic cominations like "First_Name", "First_Name Last_Name" or "Title First_Name Last_Name". The user can enter flag --help for more information
*/

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>


int error(void);
void help(void);
int name_flag(int num_arg, char *argv[]);
bool is_title_present(char *test, char *titles[]);


int main(int argc, char *argv[])
{ //[argv[0] or argc=1 is null], [argv[1] or argc=2 is the tag], [argv[2] or argc=3 is the title or the first name, argv[3] or argc=4 is the first anem or last name] and [argv[4] or argc=5 is the last name]
	
	//calls the help function if flag is --help
	if (argc < 2) //prints error if there is no flag or argument.
	{
		error();
	}
	else if (strcmp(argv[1], "--help") == 0)
	{
		help();
		return EXIT_SUCCESS;
	}
	else if (strcmp(argv[1], "-w") == 0) //prints "Hello World!" when flag is -w, but prints error statement if user gives additional arguments after the -w flag
	{
		if (argc > 2) //checks if more arguments after flag
		{	
			error(); //prints error
		}
		else
		{
			printf("Hello World!\n"); //prints "Hello World!" if no more arguments after flag
			return EXIT_SUCCESS;
		}
	}
	else if (strcmp(argv[1], "-n") == 0) //prints "Hello <name>" when user gives -n flag
	{
		name_flag(argc, argv); //options with -n flag
	}
	else //prints error statement in any other case
	{	
		error();
	}
}

void help(void) //this function takes argv as parameter and prints the help statement whenever user types --help flag after the name of the executable file. It returns EXIT_SUCCESS
{
	printf("Usage: gr [flag] [name (if applicable)]\nA simple program to say hello. It prints a default greeting or greets a specific name based on the flags you provide.\nOptions:\n [-w]\t\tPrint a standard \"Hello, World!\" greeting.\n [-n <first name>]\n\t or\n [-n <first name> <last name>]\n\t or\n [-n <title> <first name> <last name>]\n\t\tGreet the specified NAME (e.g., gr -n Alice prints \"Hello Alice.\").\n [--help]\tDisplay this help menu and exit.\nExamples:\n  gr -w\t\t\t\tOutputs: Hello World!\n  gr -n Alice Wayne\t\tOutputs: Hello Alice.\n  gr -n Dr. Alice Wayne\t\tOutputs: Hello Dr. Wayne.\n");
}


int error(void)
//this function prints the general error statement and returns EXIT_FAILURE
{
	printf("\033[1;31mUsage: gr [-w] [-n <first>] [-n <first> <last>] [-n <title> <first> <last>]\n Try 'gr --help' for more information\n"); //general error statement for all types of errors (printed in red)
	return EXIT_FAILURE;
}


int name_flag(int num_arg, char *argv[])
//this function prints the name given according to the appropriate combinations i.e [<first_name>], [<first_name><last_name>] and [<title><first_name><last_name>]. It takes num_arg and argv as parameters and returns EXIT_SUCCESS or EXIT_FAILURE
{
	char *titles[]={"Mr.", "Mrs.", "Ms.", "Miss", "Dr.", "Prof.", "Rev.", "Lt.Gen.", "Maj.", "Gen.", "CEO", "MD.", "ED.", "Dir.", "P.Eng.", "Engg.", "King", "Queen", "Duke", "Duchess", "Earl", "Count", "Countess", "Baron", "Baroness" };  //list of acceptible titles
	int count = 0;
	if (num_arg == 2) //prints error when no arguments after -n flag
	{
		error();
	}
	else if (num_arg == 3) //prints "Hello <first name>" if only first name or first and last name are given 
	{
		if (is_title_present(argv[2], titles)) //prints error if title is given
		{
			error();
		}
		else 
		{
			printf("Hello %s.\n", argv[2]); //prints "Hello <first name>"
			return EXIT_SUCCESS;
		}
	}
	else if (num_arg == 4)
	{
		if (is_title_present(argv[2], titles) || is_title_present(argv[3], titles)) //prints error if title is given
		{
			error();
		}
		else 
		{
			printf("Hello %s.\n", argv[2]); //prints "Hello <first name>"
			return EXIT_SUCCESS;
		}
	}
	else if (((num_arg == 5) && (is_title_present(argv[2], titles)) && (is_title_present(argv[3], titles)== false) && is_title_present(argv[4],titles)==false)) 
	//ensures title is only given before name and name has only first and last name
	{	 
		printf("Hello %s %s.\n", argv[2], argv[4]); //prints "Hello <title> <last name>" if title, and first and last name are given
	}
	else //gives error statement in any other case with flag -n, for eg. if middle names given etc.
	{	
		error();
	}
}


bool is_title_present(char *test, char *titles[])
//checks if argument given matches any string in the 'title' array
{
	int count = 0;
	for (int i=0; i<25; i++) //checks to see if title is given by running through the length of 'titles' array
	{
		if (strcmp(test, titles[i])== 0) //compares strings; strcmp returns 0 if match found
		{
			count++;		
			return true; //prints error
			break; //breaks loop to exit program
		}
	}
	if (count == 0)
	{
		return false;
	}
}