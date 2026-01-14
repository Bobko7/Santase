#pragma once
#include "Card.h"

struct Deck {
    Card cards[24];
    int topIndex;
};

void initDeck(Deck& d);
void shuffleDeck(Deck& d);
Card drawCard(Deck& d);