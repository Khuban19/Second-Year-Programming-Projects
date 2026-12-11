#include <stdio.h>
#include <stdlib.h>
#include "string_utilities.h"

#define INPUT_SIZE 1024

int main(void) {
    char input[INPUT_SIZE + 1];

    while (fgets(input, INPUT_SIZE, stdin) != NULL) {
        trim(input);

        to_upper(input);
        printf("UPPER: %s\n", input);

        char *lower = to_lower_pure(input);
        if (lower != NULL) {
            printf("LOWER: %s\n", lower);
            free(lower);
            lower = NULL;
        }
    }

    return 0;
}