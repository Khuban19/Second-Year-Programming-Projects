#include <stdio.h>
#include <string.h>
#include "string_utilities.h"

int main(void) {
    char sample[] = "  \t hello friend \n ";
    char *first = NULL;
    char *last = NULL;

    find_content(sample, &first, &last);
    printf("Content bounds: %c...%c\n", *first, *last);

    trim(sample);
    printf("Trimmed: [%s]\n", sample);

    char blank[] = " \t\n  ";
    find_content(blank, &first, &last);
    printf("All-whitespace points to null terminator: %s\n",
           (*first == '\0' && *last == '\0') ? "yes" : "no");

    trim(blank);
    printf("Trimmed blank length: %zu\n", strlen(blank));

    return 0;
}