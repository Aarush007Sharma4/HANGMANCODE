#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_TRIES 6
#define MAX_WORD_LENGTH 50

// Function to display the hangman based on wrong attempts
void displayHangman(int wrongAttempts) {
    printf("\n");
    printf("  +---+\n");
    printf("  |   |\n");
    
    if (wrongAttempts >= 1) printf("  O   |\n");
    else printf("      |\n");
    
    if (wrongAttempts >= 4) printf(" /|\\  |\n");
    else if (wrongAttempts == 3) printf(" /|   |\n");
    else if (wrongAttempts == 2) printf("  |   |\n");
    else printf("      |\n");
    
    if (wrongAttempts >= 6) printf(" / \\  |\n");
    else if (wrongAttempts == 5) printf(" /    |\n");
    else printf("      |\n");
    
    printf("      |\n");
    printf("=========\n\n");
}


// Function to display the current state of the word
void displayWord(char word[], int wordLength, char guessed[]) {
    printf("Word: ");
    for (int i = 0; i < wordLength; i++) {
        int found = 0;
        for (int j = 0; j < strlen(guessed); j++) {
            if (word[i] == guessed[j]) {
                found = 1;
                break;
            }
        }
        if (found) printf("%c ", word[i]);
        else printf("_ ");
    }
    printf("\n");
}

// Function to check if the word is completely guessed
int isWordGuessed(char word[], int wordLength, char guessed[]) {
    for (int i = 0; i < wordLength; i++) {
        int found = 0;
        for (int j = 0; j < strlen(guessed); j++) {
            if (word[i] == guessed[j]) {
                found = 1;
                break;
            }
        }
        if (!found) return 0;
    }
    return 1;
}

// Function to check if a letter was already guessed
int isAlreadyGuessed(char letter, char guessed[]) {
    for (int i = 0; i < strlen(guessed); i++) {
        if (guessed[i] == letter) return 1;
    }
    return 0;
}

int main() {
    // Word bank
    char *words[] = {
        "programming", "computer", "hangman", "developer", 
        "keyboard", "function", "variable", "algorithm",
        "software", "hardware", "internet", "database",
        "network", "security", "encryption", "compiler"
    };
    int numWords = sizeof(words) / sizeof(words[0]);// Number of words in the bank
    
    char playAgain;
    
    do {
        // Seed random number generator
        srand(time(NULL));
        
        // Select a random word
        char *selectedWord = words[rand() % numWords];
        int wordLength = strlen(selectedWord);
        
        char guessed[26] = "";  // Store guessed letters
        int wrongAttempts = 0;
        int guessedCount = 0;
        
        printf("\n======================================\n");
        printf("    WELCOME TO HANGMAN GAME!\n");
        printf("======================================\n");
        printf("Try to guess the word letter by letter.\n");
        printf("You have %d wrong attempts allowed.\n\n", MAX_TRIES);
        
        // Main game loop
        while (wrongAttempts < MAX_TRIES && !isWordGuessed(selectedWord, wordLength, guessed)) {
            displayHangman(wrongAttempts);
            displayWord(selectedWord, wordLength, guessed);
            
            printf("\nGuessed letters: ");
            if (strlen(guessed) == 0) printf("None");
            else {
                for (int i = 0; i < strlen(guessed); i++) {
                    printf("%c ", guessed[i]);
                }
            }
            printf("\n");
            
            printf("Wrong attempts: %d/%d\n", wrongAttempts, MAX_TRIES);
            printf("\nEnter a letter: ");
            
            char guess;
            scanf(" %c", &guess);
            guess = tolower(guess);
            
            // Validate input
            if (!isalpha(guess)) {
                printf("\nPlease enter a valid letter!\n");
                continue;
            }
            
            // Check if already guessed
            if (isAlreadyGuessed(guess, guessed)) {
                printf("\nYou already guessed '%c'! Try a different letter.\n", guess);
                continue;
            }
            
            // Add to guessed letters
            guessed[guessedCount++] = guess;
            guessed[guessedCount] = '\0';
            
            // Check if the guess is correct
            int correct = 0;
            for (int i = 0; i < wordLength; i++) {
                if (selectedWord[i] == guess) {
                    correct = 1;
                    break;
                }
            }
            
            if (correct) {
                printf("\n✓ Good guess!\n");
            } else {
                printf("\n✗ Wrong guess!\n");
                wrongAttempts++;
            }
        }
        
        // Game over - display final result
        displayHangman(wrongAttempts);
        
        if (isWordGuessed(selectedWord, wordLength, guessed)) {
            printf("======================================\n");
            printf("    CONGRATULATIONS! YOU WON!\n");
            printf("======================================\n");
            printf("The word was: %s\n", selectedWord);
        } else {
            printf("======================================\n");
            printf("       GAME OVER! YOU LOST!\n");
            printf("======================================\n");
            printf("The word was: %s\n", selectedWord);
        }
        
        printf("\nDo you want to play again? (y/n): ");
        scanf(" %c", &playAgain);
        
    } while (tolower(playAgain) == 'y');
    
    printf("\nThanks for playing! Goodbye!\n\n");
    
    return 0;
}