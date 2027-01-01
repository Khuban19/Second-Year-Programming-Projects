# sfwreng-2xc3-c-basics-assignment-khuban19
Assignment 3: C Basic Assignment  
Course: SFWRENG 2XC3   
Date: 09/11/2026    
Created by: Khuban Fatima    

# Project Description:
This project is used to develop an integer checking command-line utility named ic (integer check) that reads long integers from
standard input and reports whether each number is “good” or is a palindrome. 
To understand how it works, type `--help`.                 
The ic utility is programmed entirely in C, and the project configures a CI pipeline for automated building, testing, and uploading of the executable, the testing results, and a
test coverage report     

# Installation:
To compile the project, run the provided Makefile. To add the file to the git repository, commit, push and version it; run the gitpush.sh file.

# Usage:   
The usage string for this utility is:      

` ic [-c p|g|P|G] [-s START] [-f FINISH]`      
- The options can be presented in any order.
- `-c` is used to specify whether to check for “good” or palindrome numbers. If this flag is not used, the default is “good” numbers.
- If `-s` and `-f` are used, `ic` will output all the “good” or palindrome numbers found in the given range of longs and then exit.
- If only one of `-s` or `-f` is used, the start and finish values for the range are both set to the same value.
- If neither `-s` nor `-f` are used, `ic` will accept longs from standard input and report on them one at a time until it encounters an EOF character (`Ctrl+D`). Then it will exit.

# Credits:   
This project and all files in this repository are the sole property of Khuban Fatima. References and resources used in the creation of this project include lecture and lab slides from the SFWRENG 2XC3 course taught by Dr. Sam Scott and the course textbook.

