#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_ATTRIBUTES 5
#define MAX_PLAYERS 10

typedef enum {
    QUICK_GAME = 5,
    NORMAL_GAME = 7,
    LONG_GAME = 10
} GameMode;

typedef struct {
    char name[50];
    int attributes[NUM_ATTRIBUTES];
} Card;

typedef struct {
    char name[50];
    Card *deck;
    int num_cards;
} Player;

// Function Declarations
void initializeCard(Card *card, const char *name, int attr[]);
void initializePlayer(Player *player, const char *name, int deck_size);
void shuffleDeck(Card deck[], int size);
void printCard(const Card *card);
void playRound(Player *players[], int num_players, int attributeIndices[], int *round_winner_index, int *round_max_value, int *round_loser_index, Card *played_cards[], int *num_played_cards);
int getAttributeValue(const Card *card, int attributeIndex);
void removeCard(Player *player);
int calculateWeightedValue(const Card *card, int attributeIndex);

int main() {
    srand(time(NULL));

    int num_human_players;
    Player *players[MAX_PLAYERS];
    GameMode game_mode;
    int deck_size;

    // Welcome Prompt
    printf("Welcome to the space card game!\n\n");

    // Get number of human players
    do {
        printf("Please enter the number of human players (1 to 9): ");
        scanf("%d", &num_human_players);
        if (num_human_players < 1 || num_human_players > MAX_PLAYERS - 1) {
            printf("Invalid number. Please enter a number between 1 and 9.\n");
        }
    } while (num_human_players < 1 || num_human_players > MAX_PLAYERS - 1);

    // Allocate memory for players
    int total_players = num_human_players + 1; // Allocate space for computer player
    for (int i = 0; i < total_players; i++) {
        players[i] = (Player *)malloc(sizeof(Player));
    }

    // Initialize computer player
    initializePlayer(players[0], "Computer", 0);

    // Initialize human players
    for (int i = 1; i < total_players; i++) {
        char name[50];
        printf("Enter the name for Player %d: ", i);
        scanf("%s", name);
        initializePlayer(players[i], name, 0);
    }

    // Get game mode
    printf("Select game mode:\n");
    printf("1. Quick game (5 cards per player)\n");
    printf("2. Normal game (7 cards per player)\n");
    printf("3. Long game (10 cards per player)\n");
    int mode_choice;
    do {
        printf("Enter game mode (1/2/3): ");
        scanf("%d", &mode_choice);
        switch (mode_choice) {
            case 1:
                game_mode = QUICK_GAME;
                break;
            case 2:
                game_mode = NORMAL_GAME;
                break;
            case 3:
                game_mode = LONG_GAME;
                break;
            default:
                printf("Invalid choice. Please enter 1, 2, or 3.\n");
        }
    } while (mode_choice < 1 || mode_choice > 3);

    deck_size = game_mode;

    // Allocate deck memory based on game mode
    for (int i = 0; i < total_players; i++) {
        players[i]->deck = (Card *)malloc(deck_size * sizeof(Card));
    }

    // Initialize computer player
    initializePlayer(players[0], "Computer", deck_size);

    // Initialize human players
    for (int i = 1; i < total_players; i++) {
        initializePlayer(players[i], players[i]->name, deck_size);
    }

    // Shuffle decks
    for (int i = 0; i < total_players; i++) {
        shuffleDeck(players[i]->deck, deck_size);
    }

    int rounds = 0;
    while (total_players > 1) {
        printf("\nRound %d:\n", ++rounds);

        int round_winner_index = -1;
        int round_max_value = -1;
        int round_loser_index = -1;
        Card *played_cards[MAX_PLAYERS];
        int num_played_cards = 0;

        int attributeIndices[MAX_PLAYERS]; // Array to store each player's attribute choice
        for (int i = 0; i < MAX_PLAYERS; i++) {
            attributeIndices[i] = -1; // Initialize to invalid value
        }

        // Loop through all human players first
        for (int i = 1; i < total_players; i++) {
            if (players[i]->num_cards > 0) {
                // Print current player's card
                printf("\n%s's turn:\n", players[i]->name);
                printCard(&players[i]->deck[0]);

                // Prompt for attribute choice
                int valid_input = 0;
                while (!valid_input) {
                    printf("Choose attribute to play with (0 - Thrust, 1 - Speed, 2 - Range, 3 - Payload Capacity, 4 - Fuel Efficiency): ");
                    scanf("%d", &attributeIndices[i]);

                    if (attributeIndices[i] >= 0 && attributeIndices[i] < NUM_ATTRIBUTES) {
                        valid_input = 1; // Valid input, exit the loop
                    } else {
                        printf("Invalid attribute. Please choose a valid attribute (0 - 4).\n");
                    }
                }

                // Store the card played in this round
                played_cards[num_played_cards] = &players[i]->deck[0];
                num_played_cards++;
            }
        }

        // Computer player's turn
        if (players[0]->num_cards > 0) {
            printf("\nComputer's turn:\n");
            printCard(&players[0]->deck[0]);
            attributeIndices[0] = rand() % NUM_ATTRIBUTES;
            printf("Computer chooses attribute %d\n", attributeIndices[0]);

            // Store the card played by the computer in this round
            played_cards[num_played_cards] = &players[0]->deck[0];
            num_played_cards++;
        }

        // Conduct round and get winner and loser details
        playRound(players, total_players, attributeIndices, &round_winner_index, &round_max_value, &round_loser_index, played_cards, &num_played_cards);

        // Remove used card from each player's deck
        for (int i = 0; i < total_players; i++) {
            if (players[i]->num_cards > 0) {
                removeCard(players[i]);
            }

            // Check if player is out of cards
            if (players[i]->num_cards == 0) {
                printf("%s has no cards left.\n", players[i]->name);
                // Check if this player is the winner
                if (total_players >= 2) {
                    printf("Game Ended! %s wins!\n", players[i]->name);
                    // Clean up and exit
                    for (int j = 0; j < total_players; j++) {
                        free(players[j]->deck); // Free player deck memory
                        free(players[j]); // Free player memory
                    }
                    return 0;
                }
                // Shift remaining players
                for (int j = i; j < total_players - 1; j++) {
                    players[j] = players[j + 1];
                }
                total_players--;
                i--; // Adjust index after removal
            }
        }

        // Display the round result
        if (round_winner_index != -1 && round_loser_index != -1) {
            // Move only the cards played in this round from the winner to the loser
            Player *loser = players[round_loser_index];
            Player *winner = players[round_winner_index];

            // Allocate additional space for the loser
            loser->deck = (Card *)realloc(loser->deck, (loser->num_cards + num_played_cards) * sizeof(Card));

            // Move cards from winner to loser
            for (int i = 0; i < num_played_cards; i++) {
                loser->deck[loser->num_cards + i] = *played_cards[i];
            }
            loser->num_cards += num_played_cards;

            // Display who won the round
            printf("\n    %s wins the round with attribute value %d!\n", winner->name, round_max_value);
            printf("\n    %s lost the round.\n", loser->name);
        }

        // Display the number of cards each player has
        printf("\nCurrent card count:\n");
        for (int i = 0; i < total_players; i++) {
            printf("%s has %d cards left.\n", players[i]->name, players[i]->num_cards);
        }
    }

    // End of game
    printf("\nGame Over!\n");
    for (int i = 0; i < total_players; i++) {
        free(players[i]->deck); // Free player deck memory
        free(players[i]); // Free player memory
    }

    return 0;
}

// Function Definitions
void initializeCard(Card *card, const char *name, int attr[]) {
    strcpy(card->name, name);
    for (int i = 0; i < NUM_ATTRIBUTES; i++) {
        card->attributes[i] = attr[i];
    }
}

void initializePlayer(Player *player, const char *name, int deck_size) {
    strcpy(player->name, name);
    player->deck = (Card *)malloc(deck_size * sizeof(Card));
    player->num_cards = deck_size;

    for (int i = 0; i < deck_size; i++) {
        char card_name[50];
        sprintf(card_name, "%s Card %d", name, i + 1);
        int attr[NUM_ATTRIBUTES];
        for (int j = 0; j < NUM_ATTRIBUTES; j++) {
            attr[j] = rand() % 10;
        }
        initializeCard(&player->deck[i], card_name, attr);
    }
}

void shuffleDeck(Card deck[], int size) {
    for (int i = 0; i < size; i++) {
        int rand_idx = rand() % size;
        Card temp = deck[i];
        deck[i] = deck[rand_idx];
        deck[rand_idx] = temp;
    }
}

void printCard(const Card *card) {
    printf("Card: %s\n", card->name);
    printf(" 0.Thrust: %d\n 1.Speed: %d\n 2.Range: %d\n 3.Payload Capacity: %d\n 4.Fuel Efficiency: %d\n",
           card->attributes[0], card->attributes[1], card->attributes[2],
           card->attributes[3], card->attributes[4]);
}

int getAttributeValue(const Card *card, int attributeIndex) {
    return card->attributes[attributeIndex];
}

void removeCard(Player *player) {
    if (player->num_cards > 1) {
        for (int i = 1; i < player->num_cards; i++) {
            player->deck[i - 1] = player->deck[i];
        }
    }
    player->num_cards--;
}

void playRound(Player *players[], int num_players, int attributeIndices[], int *round_winner_index, int *round_max_value, int *round_loser_index, Card *played_cards[], int *num_played_cards) {
    *round_winner_index = -1;
    *round_max_value = -1;
    *round_loser_index = -1;

    for (int i = 0; i < num_players; i++) {
        if (players[i]->num_cards > 0) {
            int attribute_value = calculateWeightedValue(&players[i]->deck[0], attributeIndices[i]);

            if (*round_max_value == -1 || attribute_value > *round_max_value) {
                *round_max_value = attribute_value;
                *round_winner_index = i;
            }

            if (*round_loser_index == -1 || attribute_value < calculateWeightedValue(&players[*round_loser_index]->deck[0], attributeIndices[*round_loser_index])) {
                *round_loser_index = i;
            }
        }
    }
}

int calculateWeightedValue(const Card *card, int attributeIndex) {
    // Defines the weights for each attribute
    float weights[NUM_ATTRIBUTES] = {1.5, 0.5, 0.7, 2.0, 1.0};
    
    // Calculate the weighted value
    return card->attributes[attributeIndex] * weights[attributeIndex];
}

