
// Made by Khuban Fatima, 400651458, fatimk9 for Labs SFWRENG 2XC3

#include <stddef.h> // Required for NULL

// the find_index function takes 3 parameters, int array called list, size of list (int) and the number or key to be found in the list. 
// It returns the index if key is found and -1 if not found
int find_index(int *list, int list_size, int key)
{
    bool found=false;
    for (int index=0; index < list_size; index++)
    {
        if(list[index] == key)
        {
            found=true;
            return index; //return index of the key
        }
    }
    if (!found)
    {
        return -1; // key doesn't exist in array
    }
}


/*find_pointer function accepts an integer array parameter with the array size and a key to search for. It returns a pointer to the first
occurrence of the key in the array, or NULL if the key does not exist in the array. It uses pointer arithmetic in a loop to search the array.*/

int* find_pointer(int *list, int list_size, int key)
{
    int *end = list + list_size; //pointer to mark array end point
    for (int *current = list; current < end; current++) //using pointer arithmetic
    {
        if (*current == key) 
        {
            return current; // pointer return
        }
    }
    return NULL; // Key was not found in the array
}

/* count accepts an integer array, a size, and a key, and returns the number of occurrences of key in a. 
Then use repeated calls to find_pointer to count the occurrences of key in the array and return the count. 
Keep calling find_pointer until it returns NULL. 
Each time it does not return NULL, call it again using the pointer it returned as the starting point of an array. 
You will need to do some pointer arithmetic to figure out what the new size of the array is.*/

int count(int *a, int n, int key) 
{
    int total = 0;
    int *p = find_pointer(a, n, key);
    while (p != NULL) 
    {
        total++;
        int next = (p - a) + 1;
        p = find_pointer(p + 1, n - next, key);
    }
    return total;
}


/*
count2d accepts a two-dimensional integer array, a size, and a key, and returns the number of occurrences of the
key in the array. Use repeated calls to count function to count the occurrences of key in each row, then return the total
*/

int count2d(int rows, int cols, int array[rows][cols], int key) //takes numbers of rows and columns as size
{
    int total = 0;

    for (int r=0; r<rows; r++) 
    {
        total += count(array[r], cols, key); // array[r] passes row 'r' as a 1D int* of length 'cols'
    }
    return total;
}


