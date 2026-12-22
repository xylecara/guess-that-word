#include "utils.h"

int main() {
    StringList words = {0};
    char word[1024];

    int err = init(word, &words);
    if (err != 0) {
        return 1;
    }

    err = game(words);
    if (err != 0) {
        return 1;
    }

    cleanup_list(&words);
    
    return 0;
}