ic: ic.c arguments.c is_good.c is_palindrome.c
	gcc ic.c arguments.c is_good.c is_palindrome.c -o ic

ictest: ic.c arguments.c is_good.c is_palindrome.c
	rm -f ictest *.gcda *.gcno *.gcov
	gcc --coverage -o my_program ic.c arguments.c is_good.c is_palindrome.c
