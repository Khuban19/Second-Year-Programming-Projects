#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int main(int argc, char *argv[])
{ //[argv[0] or argc=1 is null], [argv[1] or argc=2 is the tag], [argv[2] or argc=3 is the title or the first name, argv[3] or argc=4 is the first anem or last name] and [argv[4] or argc=5 is the last name]
	char *titles[]={"Mr.", "Mrs.", "Ms.", "Miss", "Dr.", "Prof.", "Rev.", "Lt.Gen.", "Maj.", "Gen.", "CEO", "MD.", "ED.", "Dir.", "P.Eng.", "Engg.", "King", "Queen", "Duke", "Duchess", "Earl", "Count", "Countess", "Baron", "Baroness" };
	char *error="\033[1;31mUsage: gr [-w] [-n <first>] [-n <first> <last>] [-n <title> <first> <last>]\n Try 'gr --help' for more information";
	if (argc < 2)
	{
		printf("%s\n", error);
		return EXIT_FAILURE;
	}
	else if (strcmp(argv[1], "--help") == 0)
	{
		printf("Usage: gr [flag] [name (if applicable)]\nA simple program to say hello. It prints a default greeting or greets a specific name based on the flags you provide.\nOptions:\n [-w]\t\tPrint a standard \"Hello, World!\" greeting.\n [-n <first name>]\n\t or\n [-n <first name> <last name>]\n\t or\n [-n <title> <first name> <last name>]\n\t\tGreet the specified NAME (e.g., gr -n Alice prints \"Hello Alice.\").\n [--help]\tDisplay this help menu and exit.\nExamples:\n  gr -w\t\t\t\tOutputs: Hello World!\n  gr -n Alice Wayne\t\tOutputs: Hello Alice.\n  gr -n Dr. Alice Wayne\t\tOutputs: Hello Dr. Wayne.\n");
		return EXIT_SUCCESS;
	}
	else if (strcmp(argv[1], "-w") == 0)
	{
		if (argc > 2)
		{
			printf("%s\n", error);
			return EXIT_FAILURE;
		}
		else
		{
			printf("Hello World\n");
			return EXIT_SUCCESS;
		}
	}
	else if (strcmp(argv[1], "-n") == 0)
	{
		if (argc == 2)
		{
			printf("%s\n", error);
			return EXIT_FAILURE;
		}
		else if ((argc == 3) || (argc == 4))
		{
			for (int j=0; j<25; j++)
			{
				if (strcmp(argv[2], titles[j])== 0)
				{
					printf("%s\n", error);
					break;
					return EXIT_FAILURE;
				}
			}
			printf("Hello %s\n", argv[2]);
			return EXIT_SUCCESS;
		}
		else if (argc == 5)
		{
			for (int i=0; i<25; i++)
			{
				if (strcmp(argv[2], titles[i]) == 0)
				{
					printf("Hello %s %s\n", argv[2], argv[4]);
				}
			}
		}
		else

		{
			printf("%s\n", error);
			return EXIT_FAILURE;
		}
	}
	else
	{
		printf("%s\n", error);
		return EXIT_FAILURE;
	}
}
