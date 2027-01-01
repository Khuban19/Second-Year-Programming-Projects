// Made by Khuban Fatima, 400651458, fatimk9 for Labs SFWRENG 2XC3

/*For testing, main.c file creates and initializes an array using an initializer, then calls find_index several times to test it. 
Checks edge cases and cases in which the item is not found in the list. Prints the results of the tests to standard output.
Create a makefile with a rule to compile and link main.c, array_utilities.c, and array_utilities.h.
When printing the result to standard output, you should print either “Key __NOT FOUND”, or 
“Key __ FOUND __” where the first blank is the key and the second is the integer pointed to by the pointer that was returned 
(they should be the same).*/
#include<stdio.h>
#include"array_utilities.h"

void main(void)
{
    //////////////////code for testing find_index////////////////////////////////////////////
    int my_grades[8] = {90, 80, 80, 86, 56, 92, 32, 59};

    if (find_index(my_grades, 8, 99) == -1)  //doesnt exist case
    {
        printf("finding 99:  Not found! Success!\n");
    }
    else{
        printf("Failure!\n");
    }
    printf("\nfinding 90 at index 0: "); //exists; 1s index case
    if (find_index(my_grades, 8, 90) == 0)
    {
        printf("Success!\n");
    }
    else{
        printf("Failure!\n");
    }
    printf("\nfinding 59 at index 7: "); //exists; last index case
    if (find_index(my_grades, 8, 59) == 7)
    {
        printf("Success!\n");
    }
    else{
        printf("Failure!\n");
    }
    printf("\nfinding 86 at index 3: ");  //exists; middle (4th) index
    if (find_index(my_grades, 8, 86) == 3)
    {
        printf("Success!\n");
    }
    else{
        printf("Failure!\n");
    }
    printf("\nfinding 92 at index 5: "); //exists; 1s index case
    if (find_index(my_grades, 8, 92) == 5)
    {
        printf("Success!\n");
    }
    else{
        printf("Failure!\n");
    }
    /////////////////code for find_pointer///////////////////////////
    int key;
    int *result;
    key = 99; //doesnt exist case
    result = find_pointer(my_grades, 8, key); 
    if (result == NULL)
    {
        printf("Key %d NOT FOUND\n", key);
    }
    else
    {
        printf("Key %d FOUND %d\n", key, *result);
    }
    key = 90; //doesnt exist case
    result = find_pointer(my_grades, 8, key); 
    if (result == NULL)
    {
        printf("Key %d NOT FOUND\n", key);
    }
    else
    {
        printf("Key %d FOUND %d\n", key, *result);
    }
    key = 59; //doesnt exist case
    result = find_pointer(my_grades, 8, key); 
    if (result == NULL)
    {
        printf("Key %d NOT FOUND\n", key);
    }
    else
    {
        printf("Key %d FOUND %d\n", key, *result);
    }
    key = 86; //doesnt exist case
    result = find_pointer(my_grades, 8, key); 
    if (result == NULL)
    {
        printf("Key %d NOT FOUND\n", key);
    }
    else
    {
        printf("Key %d FOUND %d\n", key, *result);
    }
    key = 92; //doesnt exist case
    result = find_pointer(my_grades, 8, key); 
    if (result == NULL)
    {
        printf("Key %d NOT FOUND\n", key);
    }
    else
    {
        printf("Key %d FOUND %d\n", key, *result);
    }
///////////////code for count///////////////////////////////////////////
    key = 80; //doesnt exist case
    *result = count(my_grades, 8, key); 
    printf("%d found in %d instances: ", key, *result);
    if (*result == 2)
    {
        printf("Success!\n");
    }
    else
    {
        printf("Failure!\n");
    }

    int math_scores[15]={56, 68,97,59,56,64,79,75,95,87,95,49, 30, 0, 28};
    key=0;
    *result= count(math_scores, 15, key); 
    printf("%d found in %d instances: ", key, *result);
    if (*result == 1)
    {
        printf("Success!\n");
    }
    else
    {
        printf("Failure!\n");
    }
    key=59;
    *result= count(math_scores, 15, key); 
    printf("%d found in %d instances: ", key, *result);
    if (*result == 1)
    {
        printf("Success!\n");
    }
    else
    {
        printf("Failure!\n");
    }
    key=95;
    *result= count(math_scores, 15, key); 
    printf("%d found in %d instances: ", key, *result);
    if (*result == 2)
    {
        printf("Success!\n");
    }
    else
    {
        printf("Failure!\n");
    }
    ///////////////////code for count2d///////////////////////////////////
    int grades[5][3]={{56, 68,97},{59,56,64},{79,75,95},{87,95,49}, {30, 0, 28}};  //grade sheet of grades in 5 subjects, each subject grade having an assignment grade, mid-term grade and final grade
    key=0;
    *result= count2d(5, 3, grades, key); 
    printf("%d found in %d instances: ", key, *result);
    if (*result == 1)
    {
        printf("Success!\n");
    }
    else
    {
        printf("Failure!\n");
    }
    key=59;
    *result= count2d(5, 3, grades, key); 
    printf("%d found in %d instances: ", key, *result);
    if (*result == 1)
    {
        printf("Success!\n");
    }
    else
    {
        printf("Failure!\n");
    }
    key=95;
    *result= count2d(5, 3, grades, key); 
    printf("%d found in %d instances: ", key, *result);
    if (*result == 2)
    {
        printf("Success!\n");
    }
    else
    {
        printf("Failure!\n");
    }
}
