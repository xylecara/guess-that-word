#ifndef GTW_INCLUDE_UTILS_H
#define GTW_INCLUDE_UTILS_H

#include <stddef.h>

typedef struct {
    char **items;
    size_t count;
    size_t capacity;
} StringList;

int list_add(StringList *, const char *);
int cleanup_list(StringList *);
int init(char *, StringList *);
int game(StringList);

#endif