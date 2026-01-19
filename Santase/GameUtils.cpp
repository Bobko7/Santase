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

int getCardPoints(Card c) {
    if (c.rank == NINE) return 0;
    if (c.rank == JACK) return 2;
    if (c.rank == QUEEN) return 3;
    if (c.rank == KING) return 4;
    if (c.rank == TEN) return 10;
    if (c.rank == ACE) return 11;
    return 0;
}

int determineTrickWinner(Card c1, Card c2, Suit trump) {
    if (c1.suit == c2.suit) {
        if (getCardPoints(c1) > getCardPoints(c2)) return 1;
        if (getCardPoints(c2) > getCardPoints(c1)) return 2;
        if (c1.rank > c2.rank) return 1;
        else return 2;
    }
    if (c2.suit == trump) return 2;
    return 1;
}

void initGame(Game& g) {
    initPlayer(g.p1, "Player 1");
    initPlayer(g.p2, "Player 2");
    g.currentPlayer = 1;
    g.isTableEmpty = true;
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

void resetRound(Game& g) {
    g.p1.cardCount = 0;
    g.p2.cardCount = 0;
    g.currentPlayer = 1;
    g.isTableEmpty = true;
}

void runGameLoop(Game& g) {
    char command[50];
    bool running = true;
    int playIndex = -1;

    cout << "Santase Beta v0.8" << endl;

    while (running) {
        if (g.currentPlayer == 1) cout << "Player 1 > ";
        else cout << "Player 2 > ";
        cin >> command;

        if (stringsMatch(command, "start")) {
            resetRound(g);
            initDeck(g.deck);
            shuffleDeck(g.deck);
            dealInitialCards(g);

            int top = g.deck.topIndex;
            Card trump = g.deck.cards[top];
            g.deck.cards[top] = g.deck.cards[23];
            g.deck.cards[23] = trump;
            g.trumpCard = trump;
            g.trumpSuit = g.trumpCard.suit;

            cout << "Round Started." << endl;
        }
        else if (stringsMatch(command, "hand")) {
            if (g.currentPlayer == 1) printHand(g.p1);
            else printHand(g.p2);
        }
        else if (stringsMatch(command, "play")) {
            cin >> playIndex;
            Player* curr = (g.currentPlayer == 1) ? &g.p1 : &g.p2;

            if (playIndex >= 0 && playIndex < curr->cardCount) {
                Card played = curr->hand[playIndex];

                for (int i = playIndex; i < curr->cardCount - 1; i++) {
                    curr->hand[i] = curr->hand[i + 1];
                }
                curr->cardCount--;

                cout << "Played: ";
                printCard(played);
                cout << endl;

                if (g.isTableEmpty) {
                    g.cardOnTable = played;
                    g.isTableEmpty = false;
                    g.currentPlayer = (g.currentPlayer == 1) ? 2 : 1;
                }
                else {
                    Card first = g.cardOnTable;
                    Card second = played;

                    int winnerCode = determineTrickWinner(first, second, g.trumpSuit);
                    int winnerId = (g.currentPlayer == 2) ? ((winnerCode == 1) ? 1 : 2) : ((winnerCode == 1) ? 2 : 1);

                    cout << "Winner of trick: Player " << winnerId << endl;

                    int pts = getCardPoints(first) + getCardPoints(second);
                    if (winnerId == 1) g.p1.roundPoints += pts;
                    else g.p2.roundPoints += pts;

                    if (g.deck.topIndex < 24) {
                        if (winnerId == 1) {
                            g.p1.hand[g.p1.cardCount++] = drawCard(g.deck);
                        }
                        else {
                            g.p2.hand[g.p2.cardCount++] = drawCard(g.deck);
                        }

                        if (winnerId == 1) {
                            g.p2.hand[g.p2.cardCount++] = drawCard(g.deck);
                        }
                        else {
                            g.p1.hand[g.p1.cardCount++] = drawCard(g.deck);
                        }
                    }

                    g.isTableEmpty = true;
                    g.currentPlayer = winnerId;
                }
            }
        }
        else if (stringsMatch(command, "quit")) {
            running = false;
        }
    }
}