#pragma once
#include "Player.h"
#include "Deck.h"

struct Game {
    Player p1;
    Player p2;
    Deck deck;
    Card trumpCard;
    int trumpSuit;
    int currentPlayer;
    bool isTrumpDefined;
    bool isTalonClosed;
    bool isTableEmpty;
    Card cardOnTable;
};

bool stringsMatch(char input[], const char target[]);
void initGame(Game& g);
void dealInitialCards(Game& g);
void runGameLoop(Game& g);
void resetRound(Game& g);
int getCardPoints(Card c);
int determineTrickWinner(Card c1, Card c2, Suit trump);