ic: ic.c arguments.c is_good.c is_palindrome.c
	gcc ic.c arguments.c is_good.c is_palindrome.c -o ic

ictest: ic.c arguments.c is_good.c is_palindrome.c
	#rm -f ictest *.gcda *.gcno *.gcov
	gcc --coverage -fprofile-dir=. ic.c arguments.c is_good.c is_palindrome.c -o ictest

