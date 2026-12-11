#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CARDS 600
#define MAX_HAND 100
#define MAX_PLAYERS 4

// COLORS
#define RED 0
#define BLUE 1
#define GREEN 2
#define YELLOW 3
#define WILD 4

// TYPES
#define NUMBER 0
#define SKIP 1
#define REVERSE 2
#define DRAW2 3
#define WILD_CARD 4
#define WILD_DRAW4 5

// ---------- STRUCTS ----------
typedef struct {
    int color;
    int type;
    int value;
} Card;

typedef struct {
    char name[20];
    Card hand[MAX_HAND];
    int handSize;
} Player;

// ---------- GLOBALS ----------
Card deck[MAX_CARDS];
Card discardPile[MAX_CARDS];

int deckTop = -1;
int discardTop = -1;

Player players[MAX_PLAYERS];

int numPlayers;
int currentColor;
int clockwise = 1;
int drawStack = 0;
int skipNext = 0;
int mode;

// ---------- PRINT CARD ----------
void printCard(Card c) {

    char *colors[] = {
        "Red", "Blue", "Green", "Yellow", "Wild"
    };

    char *types[] = {
        "", "Skip", "Reverse",
        "Draw2", "Wild", "Draw4"
    };

    if (c.type == NUMBER)
        printf("[%s %d]", colors[c.color], c.value);

    else if (c.color == WILD)
        printf("[%s]", types[c.type]);

    else
        printf("[%s %s]", colors[c.color], types[c.type]);
}

// ---------- CREATE DECK ----------
void createDeck() {

    int i = 0;

    for (int c = 0; c < 4; c++) {

        deck[i++] = (Card){c, NUMBER, 0};

        for (int v = 1; v <= 9; v++) {

            deck[i++] = (Card){c, NUMBER, v};
            deck[i++] = (Card){c, NUMBER, v};
        }

        for (int k = 0; k < 2; k++) {

            deck[i++] = (Card){c, SKIP, 20};
            deck[i++] = (Card){c, REVERSE, 20};
            deck[i++] = (Card){c, DRAW2, 20};
        }
    }

    for (int k = 0; k < 4; k++)
        deck[i++] = (Card){WILD, WILD_DRAW4, 50};

    for (int k = 0; k < 4; k++)
        deck[i++] = (Card){WILD, WILD_CARD, 50};

    deckTop = i - 1;
}

// ---------- SHUFFLE ----------
void shuffleDeck() {

    for (int i = deckTop; i > 0; i--) {

        int j = rand() % (i + 1);

        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// ---------- DRAW CARD ----------
void drawCard(int playerIndex) {

    if (deckTop < 0)
        return;

    players[playerIndex]
        .hand[players[playerIndex].handSize]
            = deck[deckTop];

    players[playerIndex].handSize++;

    deckTop--;
}

// ---------- DRAW MULTIPLE ----------
void drawMultiple(int playerIndex, int count) {

    for (int i = 0; i < count; i++)
        drawCard(playerIndex);
}

// ---------- REMOVE CARD ----------
void removeCard(int playerIndex, int index) {

    for (int i = index;
         i < players[playerIndex].handSize - 1;
         i++) {

        players[playerIndex].hand[i]
            = players[playerIndex].hand[i + 1];
    }

    players[playerIndex].handSize--;
}

// ---------- CAN PLAY ----------
int canPlay(Card c, Card top) {

    // Draw stack active
    if (drawStack > 0) {

        if (c.type == DRAW2 ||
            c.type == WILD_DRAW4)
            return 1;

        return 0;
    }

    // Wild always playable
    if (c.color == WILD)
        return 1;

    // Same color
    if (c.color == currentColor)
        return 1;

    // Same special type
    if (c.type != NUMBER &&
        c.type == top.type)
        return 1;

    // Same number
    if (c.type == NUMBER &&
        c.value == top.value)
        return 1;

    return 0;
}

// ---------- AI COLOR CHOICE ----------
int chooseBestColor(int playerIndex) {

    int colorCount[4] = {0};

    for (int i = 0;
         i < players[playerIndex].handSize;
         i++) {

        Card temp =
            players[playerIndex].hand[i];

        if (temp.color >= 0 &&
            temp.color <= 3) {

            colorCount[temp.color]++;
        }
    }

    int bestColor = 0;

    for (int i = 1; i < 4; i++) {

        if (colorCount[i] >
            colorCount[bestColor]) {

            bestColor = i;
        }
    }

    return bestColor;
}

// ---------- MAIN ----------
int main() {

    srand(time(NULL));

    // ---------- MODE ----------
    printf("Choose Mode:\n");
    printf("1. Manual Multiplayer\n");
    printf("2. VS AI\n");

    printf("Enter choice: ");
    scanf("%d", &mode);

    // ---------- AI MODE ----------
    if (mode == 2) {

        numPlayers = 2;

        strcpy(players[0].name, "You");
        strcpy(players[1].name, "AI");

        players[0].handSize = 0;
        players[1].handSize = 0;
    }

    // ---------- MANUAL MODE ----------
    else {

        printf("Enter number of players (2-4): ");
        scanf("%d", &numPlayers);

        for (int i = 0; i < numPlayers; i++) {

            printf("Player %d name: ", i + 1);

            scanf("%s", players[i].name);

            players[i].handSize = 0;
        }
    }

    // ---------- GAME SETUP ----------
    createDeck();
    shuffleDeck();

    // Deal cards
    for (int i = 0; i < numPlayers; i++)
        drawMultiple(i, 7);

    // ---------- FIRST CARD ----------
    while (1) {

        Card first = deck[deckTop];
        deckTop--;

        if (first.type == WILD_CARD ||
            first.type == WILD_DRAW4) {

            deck[++deckTop] = first;
            shuffleDeck();
        }
        else {

            discardPile[++discardTop] = first;

            currentColor = first.color;

            break;
        }
    }

    int currentPlayer = 0;

    // ---------- GAME LOOP ----------
    while (1) {

        Card top = discardPile[discardTop];

        printf("\n===========================\n");

        printf("Turn: %s\n",
               players[currentPlayer].name);

        printf("Top Card: ");
        printCard(top);
        printf("\n");

        char *colors[] = {
            "Red", "Blue", "Green", "Yellow"
        };

        printf("Current Color: %s\n",
               colors[currentColor]);

        if (drawStack > 0)
            printf("Draw Stack: %d\n", drawStack);

        // ---------- SHOW HAND ----------
        if (!(mode == 2 && currentPlayer == 1)) {

            printf("\nYour Cards:\n");

            for (int i = 0;
                 i < players[currentPlayer].handSize;
                 i++) {

                printf("%d: ", i + 1);

                printCard(
                    players[currentPlayer].hand[i]
                );

                printf("\n");
            }
        }

        int validMove = 0;

        // ====================================================
        // ====================== AI TURN =====================
        // ====================================================

        if (mode == 2 && currentPlayer == 1) {

            printf("\nAI is thinking...\n");

            int played = 0;

            // ---------- DRAW STACK ----------
            if (drawStack > 0) {

                for (int i = 0;
                     i < players[currentPlayer].handSize;
                     i++) {

                    Card picked =
                        players[currentPlayer].hand[i];

                    if (picked.type == DRAW2 ||
                        picked.type == WILD_DRAW4) {

                        printf("AI stacked: ");

                        printCard(picked);
                        printf("\n");

                        discardPile[++discardTop]
                            = picked;

                        removeCard(currentPlayer, i);

                        if (picked.type == DRAW2)
                            drawStack += 2;

                        if (picked.type == WILD_DRAW4)
                            drawStack += 4;

                        if (picked.color == WILD) {

                            currentColor =
                                chooseBestColor(
                                    currentPlayer
                                );

                            printf(
                                "AI changed color to %s\n",
                                colors[currentColor]
                            );
                        }
                        else {
                            currentColor =
                                picked.color;
                        }

                        played = 1;
                        break;
                    }
                }

                // AI cannot stack
                if (!played) {

                    printf("AI draws %d cards.\n",
                           drawStack);

                    drawMultiple(currentPlayer,
                                 drawStack);

                    drawStack = 0;
                    skipNext = 1;
                }

                validMove = 1;
            }

            // ---------- NORMAL AI ----------
            else {

                for (int i = 0;
                     i < players[currentPlayer].handSize;
                     i++) {

                    Card picked =
                        players[currentPlayer].hand[i];

                    if (canPlay(picked, top)) {

                        printf("AI played: ");

                        printCard(picked);
                        printf("\n");

                        discardPile[++discardTop]
                            = picked;

                        removeCard(currentPlayer, i);

                        if (picked.type == DRAW2)
                            drawStack += 2;

                        if (picked.type == WILD_DRAW4)
                            drawStack += 4;

                        if (picked.type == SKIP)
                            skipNext = 1;

                        if (picked.type == REVERSE) {

                            clockwise = !clockwise;

                            if (numPlayers == 2)
                                skipNext = 1;
                        }

                        if (picked.color == WILD) {

                            currentColor =
                                chooseBestColor(
                                    currentPlayer
                                );

                            printf(
                                "AI changed color to %s\n",
                                colors[currentColor]
                            );
                        }
                        else {
                            currentColor =
                                picked.color;
                        }

                        played = 1;

                        if (players[currentPlayer]
                                .handSize == 0) {

                            printf("\nAI WINS!\n");
                            return 0;
                        }

                        break;
                    }
                }

                // AI draws
                if (!played) {

                    drawCard(currentPlayer);

                    printf("AI drew a card.\n");
                }

                validMove = 1;
            }
        }

        // ====================================================
        // ==================== HUMAN TURN ====================
        // ====================================================

        while (!validMove) {

            int choice;

            printf(
                "Choose card (1-%d) or 0 to draw: ",
                players[currentPlayer].handSize
            );

            scanf("%d", &choice);

            // Invalid choice
            if (choice < 0 ||
                choice >
                players[currentPlayer].handSize) {

                printf("Invalid choice!\n");
                continue;
            }

            // ---------- DRAW STACK ----------
            if (drawStack > 0) {

                if (choice == 0) {

                    printf("Drawing %d cards...\n",
                           drawStack);

                    drawMultiple(currentPlayer,
                                 drawStack);

                    drawStack = 0;

                    skipNext = 1;

                    validMove = 1;

                    break;
                }

                Card picked =
                    players[currentPlayer]
                        .hand[choice - 1];

                if (picked.type == DRAW2 ||
                    picked.type == WILD_DRAW4) {

                    discardPile[++discardTop]
                        = picked;

                    removeCard(currentPlayer,
                               choice - 1);

                    if (picked.type == DRAW2)
                        drawStack += 2;

                    if (picked.type == WILD_DRAW4)
                        drawStack += 4;

                    if (picked.color == WILD) {

                        int newColor;

                        printf(
                            "Choose Color:\n"
                            "0.Red\n"
                            "1.Blue\n"
                            "2.Green\n"
                            "3.Yellow\n"
                        );

                        scanf("%d", &newColor);

                        currentColor = newColor;
                    }
                    else {
                        currentColor =
                            picked.color;
                    }

                    validMove = 1;
                }
                else {

                    printf(
                        "You must play +2/+4 or draw.\n"
                    );
                }

                continue;
            }

            // ---------- DRAW ----------
            if (choice == 0) {

                drawCard(currentPlayer);

                printf("You drew a card.\n");

                validMove = 1;
            }

            // ---------- PLAY ----------
            else {

                Card picked =
                    players[currentPlayer]
                        .hand[choice - 1];

                if (canPlay(picked, top)) {

                    discardPile[++discardTop]
                        = picked;

                    removeCard(currentPlayer,
                               choice - 1);

                    if (picked.type == DRAW2)
                        drawStack += 2;

                    if (picked.type == WILD_DRAW4)
                        drawStack += 4;

                    if (picked.type == SKIP)
                        skipNext = 1;

                    if (picked.type == REVERSE) {

                        clockwise = !clockwise;

                        if (numPlayers == 2)
                            skipNext = 1;
                    }

                    if (picked.color == WILD) {

                        int newColor;

                        printf(
                            "Choose Color:\n"
                            "0.Red\n"
                            "1.Blue\n"
                            "2.Green\n"
                            "3.Yellow\n"
                        );

                        scanf("%d", &newColor);

                        currentColor = newColor;
                    }
                    else {
                        currentColor =
                            picked.color;
                    }

                    if (players[currentPlayer]
                            .handSize == 0) {

                        printf(
                            "\n%s WINS!\n",
                            players[currentPlayer]
                                .name
                        );

                        return 0;
                    }

                    validMove = 1;
                }
                else {

                    printf(
                        "Invalid move! Try again.\n"
                    );
                }
            }
        }

        // ---------- NEXT TURN ----------
        int steps = (skipNext == 1) ? 2 : 1;

        skipNext = 0;

        for (int i = 0; i < steps; i++) {

            if (clockwise)
                currentPlayer =
                    (currentPlayer + 1)
                    % numPlayers;

            else
                currentPlayer =
                    (currentPlayer - 1
                     + numPlayers)
                    % numPlayers;
        }
    }

    return 0;
}