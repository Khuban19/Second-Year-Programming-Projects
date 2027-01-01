#include <stdlib.h>
#include <string.h>
#include "string_utilities.h"

/* Exercise 1: Convert lowercase 'a'-'z' to uppercase 'A'-'Z' in place. */
void to_upper(char *s) {
    if (s == NULL) {
        return;
    }
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = (char)(s[i] - ('a' - 'A'));
        }
    }
}

/* Exercise 2: Return a newly allocated lowercase copy with no side effects. */
char *to_lower_pure(const char *s) {
    if (s == NULL) {
        return NULL;
    }
    size_t len = strlen(s);
    char *copy = (char *)malloc(len + 1);
    if (copy == NULL) {
        return NULL;
    }
    strcpy(copy, s);
    for (size_t i = 0; i < len; i++) {
        if (copy[i] >= 'A' && copy[i] <= 'Z') {
            copy[i] = (char)(copy[i] + ('a' - 'A'));
        }
    }
    return copy;
}

/* Exercise 3: Set *first and *last to first and last non-whitespace chars
 * (' ', '\t', '\n'), or both to '\0' if none exist. */
void find_content(char *s, char **first, char **last) {
    if (s == NULL || first == NULL || last == NULL) {
        return;
    }

    char *p = s;
    while (*p == ' ' || *p == '\t' || *p == '\n') {
        p++;
    }

    if (*p == '\0') {
        *first = p;
        *last = p;
        return;
    }

    *first = p;
    char *end = p;
    while (*end != '\0') {
        end++;
    }
    end--; /* step back onto last character before '\0' */

    while (end > *first && (*end == ' ' || *end == '\t' || *end == '\n')) {
        end--;
    }
    *last = end;
}

/* Exercise 4: Trim leading/trailing whitespace in place using find_content. */
char *trim(char *s) {
    if (s == NULL) {
        return NULL;
    }
    char *first = NULL;
    char *last = NULL;
    find_content(s, &first, &last);

    if (*first == '\0') {
        s[0] = '\0';
        return s;
    }

    size_t new_len = (size_t)(last - first) + 1;
    memmove(s, first, new_len);
    s[new_len] = '\0';
    return s;
}