#include "utils.h"
#include <stdlib.h>
#include <time.h>

int main() {
    srand((unsigned int)time(NULL)); // Used so tha random doesnt give me the same 5 words everytime.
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