validator: validation.c test.c validation.h
	gcc -o validation validation.c test.c 

suji_sudoku: gui_demo.c gui.c validation.c board.c solver.c solver.h validation.h board.h
	gcc -o suji_sudoku gui_demo.c gui.c validation.c board.c solver.c $$(sdl2-config --cflags --libs) -lSDL2_ttf

coverage: test.c board.c solver.c validation.c board.h solver.h validation.h
	gcc -o suji --coverage test.c board.c solver.c validation.c

