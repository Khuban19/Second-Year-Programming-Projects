# sfwreng-2xc3-team-assignment-group-15

## SUJI SUDOKU!

## Project Description
The Sudoku app implements a real Sudoku game where the user enters numbers from 0-9, unique to their corresponding block, row and column.  
The game is programmed in C and uses a Graphical User Interface for easy use.
The game is designed to be interactive and easy to use, and helps users develop critical thinking.
Challenges we overcame (optional)
Future planned features (optional)

## Installation Instructions
- To compile the project, run `make ./suji_sudoku`   
- To install the SDL library used by the project, run `sudo apt-get update && sudo apt-get install -y libsdl2-dev libsdl2-ttf-dev`
- Run `./suji_sudoku` to launch the game

## Usage
### Gameplay & Features
The players fill in the empty boxes with numbers from 0-9 and try to complete the puzzle. The game has features to let players check their answers, get hints, and it also solves the puzzle once prompted by the user (plus resets the puzzle when needed).

## Usage & Help
### Usage String
```
./suji_sudoku [--help [solver|board|validation|va|gui]]
```
### Help Information
- ./suji_sudoku --help — Displays the usage string and lists the available component help topics (solver, board, validation, va, gui).
- ./suji_sudoku --help solver — Shows help for the Sudoku solving and hint generation module (solve_board(), get_hint()).
- ./suji_sudoku --help board — Shows help for the 9x9 Sudoku board module.
- ./suji_sudoku --help validation — Shows help for the validation module, which validates digit bounds, row/column/3x3 box uniqueness, hidden-solution matching on moves, and puzzle completion.
- ./suji_sudoku --help gui — Shows help for the SDL2 / SDL2_ttf graphical user interface module.   
### Examples of how to use the app
```bash
make suji_sudoku
./suji_sudoku
```
### View Component Help
```bash
./suji_sudoku --help
./suji_sudoku --help solver
./suji_sudoku --help board
./suji_sudoku --help validation
./suji_sudoku --help va
./suji_sudoku --help gui
```
- The players fill in the empty boxes with numbers from 0-9 and try to complete the puzzle. The game has features to let players check their answers, get hints, and it also solves the puzzle once prompted by the user.

## Credits
This game has been developed by Khuban Fatima (@Khuban19), Sadia Nawshin (@Sadia0905), Yasmin Shafeyy(@Yasminlshafei) and Shahd Safi(@ShahdSafi) for the SFWRENG 2XC3 course project.
Reference material used for development of this project includes course lectures and tutorials delivered by Dr. Sam Scott and his teaching assistants (Meena and Karan).
