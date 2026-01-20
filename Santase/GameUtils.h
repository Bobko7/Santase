#pragma once
#include "Deck.h"
#include "Player.h"

struct Game {
    Deck deck;
    Player p1;
    Player p2;

    Card trumpCard;
    Suit trumpSuit;
    bool isTrumpDefined;

    int currentPlayer;
    bool isTalonClosed;

    Card cardOnTable;
    bool isTableEmpty;
};

bool stringsMatch(char input[], const char target[]);
bool hasSuit(Player p, Suit s);
void resetRound(Game& g);
bool isValidMove(Game& g, Player p, int cardIndex);
int calculateGamePoints(int loserPoints);

void initGame(Game& g);
void runGameLoop(Game& g);
int determineTrickWinner(Card c1, Card c2, Suit trump);
void dealInitialCards(Game& g);