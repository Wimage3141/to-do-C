#include "util.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

char *tolower_string(char *str) {
    if (!str) return NULL;

    size_t n = strlen(str);
    char *new_str = malloc(n + 1);
    for(int i = 0; i < n; i++) {
        new_str[i] = tolower(str[i]);
    }

    new_str[n] = '\0';
    return new_str;
}

char *strip(char *s) {
    size_t strsz = strlen(s);
    char *new_s = malloc(strsz * sizeof(char));
    size_t start, end;
    
    // right strip
    int i = 0, j = 0;
    while(i < strsz && s[i] == ' ')
        i++;
    start = i;
    
    // left strip
    i = strsz - 1;
    while(i >= 0 && s[i] == ' ') {
        i--;
    }
    end = i;
    
    for(int i = start; i <= end; i++) {
        new_s[j] = s[i];
        j++;
    }

    return new_s;
}