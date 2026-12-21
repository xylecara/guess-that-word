#include "utils.h"
#include <stdio.h>

int init(char *word, StringList *words) {
    FILE *fp;
    //StringList init_words = {0};
    fp = fopen("words.txt", "r");
    if (fp == NULL) {
        return 1;
    }

    while (fgets(word, sizeof word, fp) != NULL) {
        int err = list_add(words, word);
        if (err != 0) {
            return 1;
        }
    }

    
    fclose(fp);
    return 0;
}