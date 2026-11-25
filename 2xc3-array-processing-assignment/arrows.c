//made by Khuban Fatima for Assignment 04 SFWRENG 2XC3

#include "arrows.h"
#include <stdlib.h>

/* Returns true if `ch` is one of the four valid arrow characters. */
static bool is_arrow(char ch) 
{
    return ch == '<' || ch == '>' || ch == '^' || ch == 'v';
}


/* Returns true if `ch` is whitespace. */
static bool is_space_char(int ch) 
{
    return ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t' || ch == '\v' || ch == '\f';
}


/* this function reads the puzzle from a file or stdin and sets the row and col counts,
   and takes file, rows, and cols as parameters and returns the puzzle buffer or NULL */
char *read_puzzle(FILE *file, int *rows, int *cols) 
{
    if (!file || !rows || !cols) 
    {
        fprintf(stderr, "Error: invalid input stream or dimensions.\n");
        return NULL;
    }
    /* First integer in the puzzle format specifies the column count C. */
    int c = 0;
    if (fscanf(file, "%d", &c) != 1 || c <= 0) 
    {
        fprintf(stderr, "Error: invalid column count.\n");
        return NULL;
    }
    /* Row count R is unknown upfront, so grow the flat buffer dynamically. */
    char *buf = NULL;
    size_t cap = 0;
    size_t len = 0;
    int ch;
    while ((ch = fgetc(file)) != EOF) 
    {
        /* Whitespace is allowed between tokens/lines in the puzzle file. */
        if (is_space_char(ch)) 
        {
            continue;
        }
        /* Reject any non-whitespace character that is not a valid arrow. */
        if (!is_arrow((char)ch)) 
        {
            fprintf(stderr, "Error: invalid character '%c' in puzzle.\n", ch);
            free(buf);
            return NULL;
        }
        /* Double buffer capacity when full. */
        if (len == cap) 
        {
            size_t next_cap = (cap == 0) ? (size_t)c * 4 : cap * 2;
            char *next_buf = realloc(buf, next_cap);
            if (!next_buf) 
            {
                fprintf(stderr, "Error: memory allocation failed.\n");
                free(buf);
                return NULL;
            }
            buf = next_buf;
            cap = next_cap;
        }
        buf[len++] = (char)ch;
    }
    if (ferror(file)) 
    {
        fprintf(stderr, "Error: failed reading input.\n");
        free(buf);
        return NULL;
    }
    /* Total cells must be non-zero and an exact multiple of column count C. */
    if (len == 0 || len % (size_t)c != 0) 
    {
        fprintf(stderr, "Error: incomplete or invalid puzzle grid.\n");
        free(buf);
        return NULL;
    }
    *rows = (int)(len / (size_t)c);
    *cols = c;
    return buf;
}


/* this function makes a copy of the puzzle board,
   and takes board, rows, and cols as parameters and returns the new board copy or NULL */
char *copy_puzzle(const char *board, int rows, int cols) 
{
    if (!board || rows <= 0 || cols <= 0) 
    {
        return NULL;
    }
    size_t total = (size_t)rows * (size_t)cols;
    char *copy = malloc(total);
    if (!copy) 
    {
        fprintf(stderr, "Error: memory allocation failed.\n");
        return NULL;
    }
    for (size_t i = 0; i < total; i++) 
    {
        copy[i] = board[i];
    }
    return copy;
}


/* this function prints the puzzle board to an output stream,
   and takes file, board, rows, and cols as parameters and returns nothing */
void print_puzzle(FILE *file, const char *board, int rows, int cols) 
{
    /* Cast flat char pointer to a 2D row pointer for clean indexing. */
    const char (*grid)[cols] = (const char (*)[cols])board;
    for (int r = 0; r < rows; r++) 
    {
        for (int c = 0; c < cols; c++) 
        {
            fputc(grid[r][c], file);
        }
        fputc('\n', file);
    }
}