#include "Deck.h"
#include <cstdlib>

void initDeck(Deck& d) {
    d.topIndex = 0;
    int counter = 0;

    for (int s = 0; s < 4; s++) {
        for (int r = 0; r < 6; r++) {
            d.cards[counter].suit = (Suit)s;
            d.cards[counter].rank = (Rank)r;
            counter++;
        }
    }
}

void shuffleDeck(Deck& d) {
    for (int i = 0; i < 24; i++) {
        int randomIndex = rand() % 24;

        Card temp = d.cards[i];
        d.cards[i] = d.cards[randomIndex];
        d.cards[randomIndex] = temp;
    }
}

Card drawCard(Deck& d) {
    Card c = d.cards[d.topIndex];
    d.topIndex++;
    return c;
}