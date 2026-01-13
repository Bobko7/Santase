#pragma once
#include <iostream>

using namespace std;

enum Suit {
    CLUBS = 0,
    DIAMONDS = 1,
    HEARTS = 2,
    SPADES = 3
};

enum Rank {
    NINE = 0,
    JACK = 1,
    QUEEN = 2,
    KING = 3,
    TEN = 4,
    ACE = 5
};

struct Card {
    Rank rank;
    Suit suit;
};

void printCard(Card c);
int getCardPoints(Card c);