#ifndef STRING_UTILITIES_H
#define STRING_UTILITIES_H

void to_upper(char *s);
char *to_lower_pure(const char *s);
void find_content(char *s, char **first, char **last);
char *trim(char *s);

#endif