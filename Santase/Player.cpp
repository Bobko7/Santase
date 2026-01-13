#include "Player.h"
#include <iostream>

using namespace std;

void myStrCpy(char dest[], const char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

void initPlayer(Player& p, const char* name) {
    myStrCpy(p.name, name);
    p.cardCount = 0;
    p.roundPoints = 0;
    p.gamePoints = 0;
    p.tricksWon = 0;
}

void printHand(Player p) {
    cout << "Hand: [ ";
    for (int i = 0; i < p.cardCount; i++) {
        printCard(p.hand[i]);
        cout << " ";
    }
    cout << "]" << endl;
}

Card removeCard(Player& p, int index) {
    Card played = p.hand[index];

    for (int i = index; i < p.cardCount - 1; i++) {
        p.hand[i] = p.hand[i + 1];
    }

    p.cardCount--;
    return played;
}