#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char **items;
    size_t count;
    size_t capacity;
} StringList;

int list_add(StringList *list, const char *text) {
    if (list == NULL) {
        return 1;
    }
    
    if (text == NULL) {
        perror("No string detected");
        return 1;
    }

    // Reallocates memory to increase the capacity on how
    // many items can be added into the list. Only starts up
    // if the count and capacity is full to make more capacity.
    if (list->count == list->capacity) {
        size_t new_capacity;
        if (list->capacity == 0) {
            new_capacity = 4;
        } else {
            new_capacity = list->capacity * 2;
        }
            
        char **temp = realloc(list->items, new_capacity * sizeof(*temp));
        if (!temp) {
            return 1;
        }
        list->items = temp;
        list->capacity = new_capacity;
    }

    // Allocates new memory for the new text 
    // and copies it to the buffer.
    size_t len = strlen(text) + 1;
    char *text_buf = malloc(len);
    if (!text_buf) {
        return 1;
    }
    strcpy(text_buf, text);

    // Add the newest text from the buffer
    // into the very last position item list array
    // and adds that up to the text count.
    list->items[list->count] = text_buf;
    list->count++;

    return 0;
}

// Always remember to use this when done with the
// list of strings to avoid risking a memory leak.
int cleanup_list(StringList *list) {
    if (!list) {
        return 1;
    }
    
    for (size_t i = 0; i < list->count; i++) {
        free(list->items[i]);
    }
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;

    return 0;
}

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