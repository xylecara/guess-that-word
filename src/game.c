#include "utils.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// Flushes the input so that you can use 
// scanf more properly like in the 'h' case
// which scanf skips if you dont flush before.
static void flush_stdin(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

// Trims new lines because the text file brings \ns in the
// string and makes the game completely unplayable.
static void new_line_trimmer(char *untrimmed, char *trimmed) {
    for (int i = 0; i < strlen(untrimmed); i++) {
        if (untrimmed[i] != '\n') {
            trimmed[i] = untrimmed[i];
        } else {
            trimmed[i] = '\0';
            break;
        }
    }
}

static void compare(char *correct_answer, char *player_answer, char *discovered) {
    for (int i = 0; i < strlen(correct_answer); i++) {
        if (strlen(player_answer) < i){
            break;
        }

        if (discovered[i] != '-') {
            continue;
        }

        if (player_answer[i] == correct_answer[i]) {
            discovered[i] = correct_answer[i];
        }
    }
}

int play_game(StringList words) {
    int playing = 1, round_active = 1, first_discovered = 1, exit_options = 1; // Integers used for boolean like features
    int  word_idx, attempts = 0;
    char *untrimmed_answer, trimmed_answer[1025], player_answer[1025], discovered_letters[1025]; // Strings
    char input;

    while (playing) {
        exit_options = 1;
        word_idx = rand() % words.count + 1;
        untrimmed_answer = words.items[word_idx];
        new_line_trimmer(untrimmed_answer, trimmed_answer);

        if (first_discovered) {
            for (int i = 0; i < strlen(trimmed_answer); i++) {
                discovered_letters[i] = '-';
            }

            first_discovered = 0;
        }

        printf("\033[2J\033[H");
        printf("Guess That Word!\n> ");
        while (round_active) {
            if (attempts >= 5) {
                printf("\033[2J\033[H");
                printf("No more attempts left, you lost\n");
                round_active = 0;
                break;
            }
        
            if (scanf("%1024s", player_answer) != 1) {
                return -1;
            }
        
            if (strcmp(player_answer, trimmed_answer) == 0) {
                printf("\033[2J\033[H");
                printf("%s is correct! you won.\n", player_answer);
                round_active = 0;
                break;
            }

            attempts++;
            printf("\033[2J\033[H");
            compare(trimmed_answer, player_answer, discovered_letters);
            printf("\n%s\n", discovered_letters);
            printf("%s is incorrect try again. You are on attempt %d, more than 5 and you are out\033[H> ", player_answer, attempts);
        }

        flush_stdin();
        printf("Would you like to try again?[y/n]");
        while (exit_options) {
            printf("\n> ");
            if (scanf("%c", &input) != 1) {
                return -1;
            }
    
            switch (input) {
            case 'y':
                attempts = 0;
                exit_options = 0;
                round_active = 1;
                first_discovered = 1;
                break;
                
            case 'n':
                printf("\033[2J\033[H");
                exit_options = 0;
                playing = 0;
                break;
                
            default:
                printf("\033[2J\033[H");
                printf("Unknown command. Try again?[y/n]");
                break;
            }
        }
    }

    printf("Welcome to Guess That Word! \nMenu options[p - play, h - help, q - quit]\n> ");
    return 0;
}

// This is where all game loop logic will run
// though i might split the 'p' case into a different function
// to minimize the size of this function.
int game(StringList words) {
    char input;
    int err, running = 1;

    printf("\033[2J\033[H");
    printf("Welcome to Guess That Word! \nMenu options[p - play, h - help, q - quit]\n> ");
    while(running) {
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
            err = play_game(words);
            if (err != 0) {
                return 1;
            }
            break;

        case 'h':
            printf("\033[2J\033[H");
            printf(
            "                        --- Mechanics ---\n"
            "The game is pretty simple, you have 5 attempts to guess a word\n"
            "chosen from the words.txt file(you can add your own words there too!)\n"
            "you lose when you run out of attempts.\n");
            printf("Menu options[p - play, h - help, q - quit]\n> ");
            break;

        case 'q':
            running = 0;
            break;

        default:
            printf("\033[2J\033[H");
            printf("Unknown command\nMenu options[p - play, h - help, q - quit]\n> ");
            break;
        }
    }
    
    return 0;
}
