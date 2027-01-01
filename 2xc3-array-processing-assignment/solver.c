//made by Khuban Fatima for Assignment 04 SFWRENG 2XC3


/* Maps an arrow symbol to row/column step deltas (*dr, *dc). */
static void get_step(char arrow, int *dr, int *dc) 
{
    *dr = 0;
    *dc = 0;
    if (arrow == '<') 
    {
        *dc = -1;
    } else if (arrow == '>') 
    {
        *dc = 1;
    } else if (arrow == '^') 
    {
        *dr = -1;
    } else if (arrow == 'v') 
    {
        *dr = 1;
    }
}



/* Checks whether any uncleared cell (anything other than '.') lies ahead of
 * `(r, c)` in the direction of the arrow at `(r, c)`. */
static bool is_blocked(const char *board, int rows, int cols, int r, int c) 
{
    const char (*grid)[cols] = (const char (*)[cols])board;
    int dr = 0;
    int dc = 0;
    get_step(grid[r][c], &dr, &dc);
    int nr = r + dr;
    int nc = c + dc;
    while (nr >= 0 && nr < rows && nc >= 0 && nc < cols) 
    {
        if (grid[nr][nc] != '.') 
        {
            return true;
        }
        nr += dr;
        nc += dc;
    }
    return false;
}


/* this function solves the puzzle by clearing unblocked arrows to '.' and marking blocked ones 'X',
   and takes board, rows, and cols as parameters and returns nothing */
void solve_puzzle(char *board, int rows, int cols) 
{
    if (!board || rows <= 0 || cols <= 0) 
    {
        return;
    }
    char (*grid)[cols] = (char (*)[cols])board;
    bool changed = true;
    /* Repeatedly clear unblocked arrows ('.') until a pass makes no changes,
     * since clearing an arrow can unblock arrows behind it. */
    while (changed) 
    {
        changed = false;
        for (int r = 0; r < rows; r++) 
        {
            for (int c = 0; c < cols; c++) 
            {
                char cell = grid[r][c];
                if (cell == '<' || cell == '>' || cell == '^' || cell == 'v') 
                {
                    if (!is_blocked(board, rows, cols, r, c)) 
                    {
                        grid[r][c] = '.';
                        changed = true;
                    }
                }
            }
        }
    }
    /* Any remaining arrow could not be cleared and must be marked with 'X'. */
    for (int r = 0; r < rows; r++) 
    {
        for (int c = 0; c < cols; c++) 
        {
            char cell = grid[r][c];
            if (cell == '<' || cell == '>' || cell == '^' || cell == 'v') 
            {
                grid[r][c] = 'X';
            }
        }
    }
}