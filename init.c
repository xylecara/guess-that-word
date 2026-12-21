#include "utils.h"
#include <stdio.h>

int init(char *word, StringList *words) {
    FILE *fp;
    StringList init_words = {0};
    fp = fopen("words.txt", "r");
    if (fp == NULL) {
        return 1;
    }

    while (fgets(word, sizeof word, fp) != NULL) {
        int err = list_add(&init_words, word);
        if (err != 0) {
            return 1;
        }
    }

    words->items = init_words.items;
    words->capacity = init_words.capacity;
    words->count = init_words.count;
    
    fclose(fp);
    return 0;
}