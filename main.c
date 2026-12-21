#include "utils.h"
#include <stdio.h>

int main() {
    StringList words = {0};
    char word[1024];

    int err = init(word, &words);
    if (err != 0) {
        return 1;
    }
    
    
    for (size_t i = 0; i < words.count; i++) {
        printf("%s", words.items[i]);
    }
    printf("\n");

    cleanup_list(&words);
    
    return 0;
}