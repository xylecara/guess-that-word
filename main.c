#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    StringList words = {0};
    FILE *fp;
    char word[1024];

    fp = fopen("words.txt", "r");
    if (fp == NULL) {
        return 1;
    }

    while (fgets(word, sizeof word, fp) != NULL) {
        int err = list_add(&words, word);
        if (err != 0) {
            return 1;
        }
    }

    fclose(fp);

    for (size_t i = 0; i < words.count; i++) {
        printf("%s", words.items[i]);
    }
    printf("\n");

    cleanup_list(&words);
    
    return 0;
}