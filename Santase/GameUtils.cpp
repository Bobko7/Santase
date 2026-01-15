#include <iostream>
#include "GameUtils.h"

using namespace std;

bool stringsMatch(char input[], const char target[]) {
    int i = 0;
    while (input[i] != '\0' && target[i] != '\0') {
        if (input[i] != target[i]) return false;
        i++;
    }
    return (input[i] == '\0' && target[i] == '\0');
}

void initGame(Game& g) {
    initPlayer(g.p1, "Player 1");
    initPlayer(g.p2, "Player 2");
    g.currentPlayer = 1;
}

void dealInitialCards(Game& g) {
    for (int i = 0; i < 6; i++) {
        g.p1.hand[g.p1.cardCount] = drawCard(g.deck);
        g.p1.cardCount++;
    }
    for (int i = 0; i < 6; i++) {
        g.p2.hand[g.p2.cardCount] = drawCard(g.deck);
        g.p2.cardCount++;
    }
}

void runGameLoop(Game& g) {
    char command[50];
    bool running = true;

    cout << "Santase Pre-Alpha v0.1" << endl;
    cout << "Type 'start' or 'quit'." << endl;

    while (running) {
        cout << "> ";
        cin >> command;

        if (stringsMatch(command, "start")) {
            initGame(g);
            initDeck(g.deck);
            shuffleDeck(g.deck);
            dealInitialCards(g);

            g.trumpCard = g.deck.cards[g.deck.topIndex];
            g.deck.cards[g.deck.topIndex] = g.deck.cards[23];
            g.deck.cards[23] = g.trumpCard;
            g.trumpSuit = g.trumpCard.suit;

            cout << "Game started. Trump is: ";
            printCard(g.trumpCard);
            cout << endl;
        }
        else if (stringsMatch(command, "quit")) {
            running = false;
        }
        else {
            cout << "Unknown command." << endl;
        }
    }
}