#include <stdio.h>

int main() {
    FILE *fp;
    char word[1024];

    fp = fopen("words.txt", "r");

    while (fgets(word, sizeof word, fp) != NULL) {
        printf("%s", word);
    }

    fclose(fp);
    
    return 0;
}