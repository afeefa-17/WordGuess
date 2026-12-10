#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

/* Reads one whole line of typing, in small letters */
void readLine(char text[], int size)
{
    int i, c;

    if (fgets(text, size, stdin) == NULL)
        exit(0);
    if (strchr(text, '\n') == NULL)      /* throw away extra typing */
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    text[strcspn(text, "\r\n")] = '\0';
    /* remove spaces typed by mistake, and make letters small */
    c = 0;
    for (i = 0; text[i]; i++)
        if (!isspace((unsigned char)text[i]))
            text[c++] = tolower((unsigned char)text[i]);
    text[c] = '\0';
}

int main(void)
{
    /* Secret words and their hints (same order) */
    const char *words[] = {"python", "banana", "planet", "guitar", "school", "rocket"};
    const char *hints[] = {
        "A programming language (also a snake)",
        "A yellow fruit",
        "Earth is one",
        "An instrument with strings",
        "Where students learn",
        "It flies to space"
    };
    int total = 6;
    int last = -1;
    char again[20];

    srand(time(NULL));   /* so we get a different word each time */
    printf("WORD GUESSING GAME\n");

    do {
        int pick, length, lives, i;
        const char *word;
        char shown[20];   /* the letters found so far */
        char guess[50];

        do {
            pick = rand() % total;
        } while (pick == last);   /* not the same word twice in a row */
        last = pick;

        word = words[pick];
        length = strlen(word);
        lives = 4;

        for (i = 0; i < length; i++)
            shown[i] = '_';
        shown[length] = '\0';

        printf("\nHint: %s\n", hints[pick]);
        printf("Number of letters: %d\n", length);

        while (lives > 0 && strcmp(shown, word) != 0) {
            printf("\nWord: ");
            for (i = 0; i < length; i++)
                printf("%c ", shown[i]);
            printf("\nLives left: %d\nGuess the word or a letter: ", lives);
            readLine(guess, sizeof(guess));

            if (strlen(guess) == 1 && isalpha((unsigned char)guess[0])) {
                if (strchr(word, guess[0])) {
                    for (i = 0; i < length; i++)
                        if (word[i] == guess[0])
                            shown[i] = word[i];
                } else {
                    printf("Wrong letter!\n");
                    lives--;
                }
            } else if (strcmp(guess, word) == 0) {
                strcpy(shown, word);
            } else if (strlen(guess) == 0) {
                printf("Please type something.\n");
            } else {
                /* any other word is wrong, whatever its length */
                printf("Wrong word!\n");
                lives--;
                /* reveal only letters in their correct positions */
                for (i = 0; i < length && i < (int)strlen(guess); i++) {
                    if (guess[i] == word[i])
                        shown[i] = word[i];
                }
                printf("Correctly placed letters: ");
                for (i = 0; i < length; i++)
                    printf("%c ", shown[i]);
                printf("\n");
            }
        }

        if (strcmp(shown, word) == 0)
            printf("\nYou won! The word was %s\n", word);
        else {
            printf("Lives left: 0\n");
            printf("\nGame over! The word was %s\n", word);
        }

        do {
            printf("\nPlay again? (y/n): ");
            readLine(again, sizeof(again));
        } while (strcmp(again, "y") != 0 && strcmp(again, "n") != 0);

    } while (strcmp(again, "y") == 0);

    printf("Thanks for playing!\n");
    return 0;
}
