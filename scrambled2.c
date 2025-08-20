#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 5
#define MAX_LENGTH 20
#define MAX_PLAYERS 10

// Node structure for Linked List
typedef struct Node {
    char word[MAX_LENGTH];
    char scrambled[MAX_LENGTH];
    struct Node* next;
} Node;

// Function to scramble a word
void scrambleWord(const char* word, char* scrambled) {
    strcpy(scrambled, word);
    int length;
    length = strlen(scrambled);
    int i;
    for (i = 0; i < length; i++) {
        int randomIndex;
        char temp;
        randomIndex = rand() % length;
        temp = scrambled[i];
        scrambled[i] = scrambled[randomIndex];
        scrambled[randomIndex] = temp;
    }
}

// Function to create a new node
Node* createNode(const char* word) {
    Node* newNode = (Node*) malloc(sizeof(Node));
    strcpy(newNode->word, word);
    scrambleWord(newNode->word, newNode->scrambled);
    newNode->next = NULL;
    return newNode;
}

// Function to add node to Linked List
void addNode(Node** head, const char* word) {
    Node* newNode = createNode(word);
    if (*head == NULL) {
        *head = newNode;
    } else {
        Node* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

// Function to create and return the word list
Node* createWordList() {
    Node* head = NULL;
    addNode(&head, "apple");
    addNode(&head, "banana");
    addNode(&head, "cherry");
    addNode(&head, "date");
    addNode(&head, "elderberry");
    return head;
}

// Function to play the game for a single player
int playGame(Node* head) {
    srand(time(NULL));
    int score;
    score = 0;
    Node* temp = head;
    while (temp != NULL) {
        printf("Unscramble: %s\n", temp->scrambled);
        char answer[MAX_LENGTH];
        scanf("%s", answer);
        if (strcmp(answer, temp->word) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Sorry, correct answer is: %s\n", temp->word);
        }
        temp = temp->next;
    }
    return score; // Return the score for the player
}

// Function to free Linked List memory
void freeList(Node* head) {
    Node* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

// Function to display the scoreboard
void displayScoreboard(char playerNames[MAX_PLAYERS][MAX_LENGTH], int scores[MAX_PLAYERS], int playerCount) {
    printf("Scoreboard:\n");
    int i;
    for (i = 0; i < playerCount; i++) {
        printf("%s: %d\n", playerNames[i], scores[i]);
    }
}

int main() {
    printf("Welcome to Word Scramble!\n");

    char playAgain;
    do {
        // Create the word list
        Node* head = createWordList();

        // Get the number of players
        int playerCount;
        printf("Enter the number of players (1 - %d): ", MAX_PLAYERS);
        scanf("%d", &playerCount);

        if (playerCount < 1 || playerCount > MAX_PLAYERS) {
            printf("Invalid number of players. Exiting...\n");
            freeList(head);
            return 1;
        }

        char playerNames[MAX_PLAYERS][MAX_LENGTH];
        int scores[MAX_PLAYERS] = {0}; // Initialize scores to 0

        // Get player names
        int i;
        for (i = 0; i < playerCount; i++) {
            printf("Enter name for player %d: ", i + 1);
            scanf("%s", playerNames[i]);
        }

        // Play the game for each player
        for (i = 0; i < playerCount; i++) {
            printf("\n%s's turn:\n", playerNames[i]);
            scores[i] = playGame(head); // Store the score for each player
        }

        // Display the scoreboard
        displayScoreboard(playerNames, scores, playerCount);

        // Free Linked List memory
        freeList(head);

        // Ask if players want to play again
        printf("Do you want to play again? (y/n): ");
        scanf(" %c", &playAgain); // Space before %c to consume any newline characters

    } while (playAgain == 'y' || playAgain == 'Y');

    printf("Thanks for playing!\n");
    return 0;
}
