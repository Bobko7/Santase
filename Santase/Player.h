#pragma once
#include "Card.h"

struct Player {
    char name[20];
    Card hand[6];
    int cardCount;
    int roundPoints;
    int gamePoints;
    int tricksWon;
};

void initPlayer(Player& p, const char* name);
void printHand(Player p);

Card removeCard(Player& p, int index);