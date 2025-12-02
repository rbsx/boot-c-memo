#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct Flashcard {
    char question[256];
    char answer[256];
} flashcard_t;

typedef struct Deck {
    flashcard_t *cards;
    int size;
    int capacity;
} deck_t;

typedef enum Action {
    QUIZ = 1,
    LIST,
    HELP
} action_t;


deck_t *deck_create() {
    deck_t *deck = malloc(sizeof(deck_t));

    deck->size = 0;
    deck->capacity = 10;
    deck->cards = malloc(sizeof(flashcard_t) * deck->capacity);
    return deck;
}

void deck_add(deck_t *deck, flashcard_t card) {
    if (deck->size == deck->capacity) {
        deck->capacity *= 2;
        printf("realloc capacity: %d.\n", deck->capacity);
        deck->cards = realloc(deck->cards, sizeof(flashcard_t) * deck->capacity);
    }

    deck->cards[deck->size++] = card;
}

void deck_free(deck_t *deck) {
    free(deck->cards);
    free(deck);
}


int load_deck(const char *filename, deck_t *deck) {
    FILE *deck_text = fopen(filename, "r");
    if (deck_text == NULL) {
        perror("Failed to open file");
        return -1;
    }
    char line[256];
    while(fgets(line, sizeof(line), deck_text)) {
        char *pointer_to_delimeter = strchr(line, '|');
        char *pointer_to_comment = strchr(line, '#');
        if (pointer_to_delimeter == NULL || (pointer_to_comment != NULL && pointer_to_comment < pointer_to_delimeter)) {
            continue;  // Skip lines without delimiter
        }

        flashcard_t card;

        strncpy(card.question, line, pointer_to_delimeter - line);
        card.question[pointer_to_delimeter - line] = '\0';
        strncpy(card.answer, pointer_to_delimeter+1, sizeof(card.answer) - 1);
        
        char *pointer_to_newline = strchr(card.answer, '\n');
        if (pointer_to_newline != NULL) {
            *pointer_to_newline = '\0';
        }

        deck_add(deck, card);
    }
    fclose(deck_text);
    return 0;
}

int compare_case_insensitive(const char *str1, const char *str2) {
    if (strlen(str1) != strlen(str2)) {
        return 1;
    }
    for (int i=0; i<(int)strlen(str1); i++) {
        char a = str1[i];
        char b = str2[i];

        if (!a && !b) {
            return 0;
        }
        if ((!a && b) || (a && !b)) {
            return 1;
        }
        if (tolower(a) != tolower(b)) {
            return 1;
        }
    }
    return 0;
}

void run_quiz(deck_t *deck) {
    int correct = 0;
    int total = deck->size;

    for (int i=0; i<deck->size; i++) {
        flashcard_t card = deck->cards[i];
        printf("Question: %s\n", card.question);
        
        printf("Answer:");
        char user_answer[256];
        fgets(user_answer, sizeof(user_answer), stdin);
        char *pointer_to_newline = strchr(user_answer, '\n');
        if (pointer_to_newline != NULL) {
            *pointer_to_newline = '\0';
        }

        if (compare_case_insensitive(user_answer, card.answer) == 0) {
            printf("Correct!\n");
            correct++;
        } else {
            printf("Nope, right answer: %s\n", card.answer);
        }
    }

    double result = (correct/(double)total)*100;
    printf("Score: %d/%d (%.0f%%)\n", correct, total, result);
}

void list_quiz(deck_t *deck) {
    for (int i=0; i<deck->size; i++) {
        printf("%d. %s → %s\n", i+1, deck->cards[i].question, deck->cards[i].answer);
    }
}

action_t parseAction(char *action_str) {
    if (strcmp(action_str, "quiz") == 0) {
        return QUIZ;
    } else if (strcmp(action_str, "list") == 0) {
        return LIST;
    }
    return HELP;
}

int main(int argc, char *argv[]) {
    char *action_str = (argc > 1) ? argv[1] : "help";
    action_t action = parseAction(action_str);
    if (action == HELP || argc < 3) {
        printf("\nFlashcard Quiz Application\n");
        printf("Usage: %s <action> <deck_file>\n", argv[0]);
        printf("Actions:\n");
        printf("  quiz  - Start a quiz with the specified deck file\n");
        printf("  list  - List all flashcards in the specified deck file\n");
        printf("  help  - Show this help message\n");
        return 0;
    }
    
    char *deck_file = argv[2];

    if (action == QUIZ) {
        deck_t *deck = deck_create();
        load_deck(deck_file, deck);
        run_quiz(deck);
        deck_free(deck);
    }

    if (action == LIST) {
        deck_t *deck = deck_create();
        load_deck(deck_file, deck);
        list_quiz(deck);
        deck_free(deck);
    }

    return 0;
}
