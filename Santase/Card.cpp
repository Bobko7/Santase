#include "Card.h"

void printCard(Card c) {
    const char* rankNames[] = { "9", "J", "Q", "K", "10", "A" };
    const char* suitNames[] = { "C", "D", "H", "S" };

    cout << rankNames[c.rank] << suitNames[c.suit];
}

int getCardPoints(Card c) {
    int values[] = { 0, 2, 3, 4, 10, 11 };
    return values[c.rank];
}