# sfwreng-2xc3-bash-assignment-khuban19
Assignment 2: Bash Assignment  
Course: SFWRENG 2XC3   
Date: 26/10/2026    
Created by: Khuban Fatima    

# Project Description:
This project is used to develop a utility named tn that works with an adapted subset of the data for women’s and men’s tennis association
matches (WTA and ATP, respectively). The utility will allow users to find player statistics from 1968 to 2025 as well as to list the top 10 players in each
league for a given year.                             
To understand how it works, type `--help`.                 
The tn utility is programmed entirely in bash using standard input and output, pipes and filters, regular expressions, and the grep utility. 

# Installation:
To compile the project, run the provided Makefile. To add the file to the git repository, commit, push and version it; run the gitpush.sh file.

# Usage:   
The usage string for this utility is:      

`tn [<-t>] [<year>] [<men's or women's: m|M|w|W>]`      

- All command line options can be omitted, but if they are used, they must appear in the order shown above.
- The `<year>` must be a four-digit integer. If it is missing, the default value is “2025”
- If men’s or women’s is missing, the default value is `W`

When the utility is run with the `-t` flag active, it will print the top 10 players in descending order of
number of wins for the given year. When the -t flag is not used, the utility will accept a list of names
from standard input, one name per line, and print the number of wins and losses for each player

# Credits:   
This project and all files in this repository are the sole property of Khuban Fatima. References and resources used in the creation of this project include lecture and lab slides from the SFWRENG 2XC3 course taught by Dr. Sam Scott and the course textbook.



