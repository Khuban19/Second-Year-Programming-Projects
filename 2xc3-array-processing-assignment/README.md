# sfwreng-2xc3-array-processing-assignment-khuban19

Lab 8.1: Array Processing Assignment  
Course: SFWRENG 2XC3  
Date: 11/23/2026  
Created by: Khuban Fatima  

## Project Description:

This project is used to develop a command-line utility named `arrows` that reads a two-dimensional arrow puzzle (`<`, `>`, `^`, `v`),    
clears unblocked arrows (`.`) until no more can be cleared, and echoes the original puzzle followed by the solved puzzle with any remaining blocked arrows marked as `X`.     
The `arrows` utility is programmed in C across multiple source and header files, and the project configures a CI pipeline for building `arrows`, running it on `large.txt` to produce `solved.txt`, and uploading the artifacts.

## Installation:

To compile the project, run `make` using the provided Makefile.    
To add the files to the git repository, commit, push, and tag version `v1.0.0`, run Git workflow commands.

## Usage:

The usage string for this utility is:

`arrows [FILE]`

* If `[FILE]` is provided, `arrows` reads the puzzle from that file[cite: 2].
* If `[FILE]` is not specified, `arrows` reads the puzzle from standard input until EOF[cite: 2, 3].
* The first integer in the puzzle gives the number of columns (`C`), followed by `R * C` arrow characters (`<`, `>`, `^`, `v`) with optional whitespace[cite: 2, 3].
* The program prints the original puzzle, then prints the solved board where cleared arrows become `.` and unsolvable blocked arrows become `X`[cite: 2, 3].
* On invalid input or file errors, `arrows` prints an error message to standard error and exits with `EXIT_FAILURE`[cite: 5].

## Credits:

This project and all files in this repository are the sole property of Khuban Fatima. References and resources used to create this project include lecture and lab materials from the SFWRENG 2XC3 course taught by Dr. Sam Scott and the `2XC3-data` puzzle files.
