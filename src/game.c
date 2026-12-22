#include "utils.h"
#include <stdio.h>

// Flushes the input so that you can use 
// scanf more properly like in the 'h' case
// which scanf skips if you dont flush before.
static void flush_stdin(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

// This is where all game loop logic will run
// though i might split the 'p' case into a different function
// to minimize the size of this function.
int game(StringList words) {
    char input;
    int err, running = 1;

    while(running) {
        printf("\033[2J\033[H");
        printf("Welcome to Guess That Word! \nMenu options[p - play, h - help, q - quit]\n> ");
        err = scanf(" %c", &input);
        if (err == EOF) {
            break;
        }
        if (err != 1) {
            flush_stdin();
            continue;
        }
        flush_stdin();
        
        switch (input) {
        case 'p':
            printf("\033[2J\033[H");
            printf("Under constrution... comeback later.\n> ");
            err = scanf(" %c", &input);
            if (err == 1) {
                flush_stdin();
            }
            break;

        case 'h':
            printf("\033[2J\033[H");
            printf(
            "                        --- Mechanics ---\n"
            "The game is pretty simple, you have 5 attempts to guess a word\n"
            "chosen from the words.txt file(you can add your own words there too!)\n"
            "you lose when you run out of attempts [input any text to exit the instructions]\n"
            "> ");

            err = scanf(" %c", &input);
            if (err == 1) {
                flush_stdin();
            }
            break;

        case 'q':
            running = 0;
            break;

        default:
            printf("\033[2J\033[H");
            printf("Unknown command\n> ");
            err = scanf(" %c", &input);
            if (err == 1) {
                flush_stdin();
            }
            break;
        }

    }
    
    return 0;
}
