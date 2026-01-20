#include <iostream>
#include <fstream>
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

bool hasSuit(Player p, Suit s) {
    for (int i = 0; i < p.cardCount; i++) {
        if (p.hand[i].suit == s) return true;
    }
    return false;
}

void resetRound(Game& g) {
    g.p1.cardCount = 0;
    g.p1.roundPoints = 0;
    g.p1.tricksWon = 0;

    g.p2.cardCount = 0;
    g.p2.roundPoints = 0;
    g.p2.tricksWon = 0;

    g.currentPlayer = 1;
    g.isTalonClosed = false;
    g.isTrumpDefined = false;
    g.isTableEmpty = true;
}

bool isValidMove(Game& g, Player p, int cardIndex) {
    bool isDeckEmpty = (g.deck.topIndex >= 24);
    if (!g.isTalonClosed && !isDeckEmpty) return true;

    if (g.isTableEmpty) return true;

    Card led = g.cardOnTable;
    Card played = p.hand[cardIndex];

    if (hasSuit(p, led.suit)) {
        if (played.suit != led.suit) {
            cout << "Strict Rules: You must play a card of the same suit (" << led.suit << ")!" << endl;
            return false;
        }
    }
    else if (hasSuit(p, g.trumpSuit)) {
        if (played.suit != g.trumpSuit) {
            cout << "Strict Rules: You have no " << led.suit << ", so you must play a Trump!" << endl;
            return false;
        }
    }

    return true;
}

int calculateGamePoints(int loserPoints) {
    if (loserPoints == 0) return 3;
    if (loserPoints < 33) return 2;
    return 1;
}

void initGame(Game& g) {
    initPlayer(g.p1, "Player 1");
    initPlayer(g.p2, "Player 2");
    g.currentPlayer = 1;
    g.isTalonClosed = false;
    g.isTrumpDefined = false;
    g.isTableEmpty = true;
}

void dealInitialCards(Game& g) {
    for (int i = 0; i < 6; i++) {
        g.p1.hand[i] = drawCard(g.deck);
        g.p1.cardCount++;
    }
    for (int i = 0; i < 6; i++) {
        g.p2.hand[i] = drawCard(g.deck);
        g.p2.cardCount++;
    }
}

int determineTrickWinner(Card c1, Card c2, Suit trump) {
    if (c1.suit == c2.suit) {
        if (getCardPoints(c1) > getCardPoints(c2)) return 1;
        if (getCardPoints(c2) > getCardPoints(c1)) return 2;
        if (c1.rank > c2.rank) return 1;
        else return 2;
    }

    if (c2.suit == trump) return 2;
    if (c1.suit == trump) return 1;

    return 1;
}

void runGameLoop(Game& g) {
    char command[50];
    bool running = true;
    int playIndex = -1;

    cout << "Welcome to Santase (66)!" << endl;
    cout << "Type 'start' to begin." << endl;
    cout << "Type 'commands' for help." << endl;

    while (running) {
        if (g.p1.gamePoints >= 11) {
            cout << "CONGRATULATIONS! " << g.p1.name << " wins the game!" << endl;
            running = false;
            continue;
        }
        if (g.p2.gamePoints >= 11) {
            cout << "CONGRATULATIONS! " << g.p2.name << " wins the game!" << endl;
            running = false;
            continue;
        }

        if (g.isTrumpDefined) {
            cout << "-----------------------------------" << endl;
            cout << "Trump Suit: ";
            if (g.trumpSuit == 0) cout << "Clubs";
            else if (g.trumpSuit == 1) cout << "Diamonds";
            else if (g.trumpSuit == 2) cout << "Hearts";
            else cout << "Spades";

            cout << " | Bottom Card: ";
            printCard(g.trumpCard);

            cout << " | Deck: " << (24 - g.deck.topIndex) << endl;

            if (!g.isTableEmpty) {
                cout << "Card on table: ";
                printCard(g.cardOnTable);
                cout << " (Played by opponent)" << endl;
            }
        }

        if (g.currentPlayer == 1) cout << g.p1.name << " > ";
        else cout << g.p2.name << " > ";

        cin >> command;

        if (stringsMatch(command, "commands")) {
            cout << "--- COMMAND LIST ---" << endl;
            cout << "start        : Begin/Restart a round" << endl;
            cout << "play <index> : Play a card (0-5)" << endl;
            cout << "marriage <S> : Declare marriage (S = C, D, H, S)" << endl;
            cout << "switch       : Swap 9 with Trump" << endl;
            cout << "close        : Close the talon" << endl;
            cout << "stop         : Announce 66 points" << endl;
            cout << "hand         : Show your cards" << endl;
            cout << "rules        : Show card values" << endl;
            cout << "name <1/2> <name> : Change player name" << endl;
            cout << "save <name>  : Save game" << endl;
            cout << "load <name>  : Load game" << endl;
            cout << "surrender    : Forfeit the game" << endl;
            cout << "quit         : Exit program" << endl;
        }
        else if (stringsMatch(command, "surrender")) {
            cout << (g.currentPlayer == 1 ? g.p1.name : g.p2.name) << " surrenders!" << endl;
            if (g.currentPlayer == 1) cout << g.p2.name << " wins the game!" << endl;
            else cout << g.p1.name << " wins the game!" << endl;
            running = false;
        }
        else if (stringsMatch(command, "start")) {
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
            g.isTrumpDefined = true;

            cout << "Round Started." << endl;
        }
        else if (stringsMatch(command, "stop")) {
            Player* curr = (g.currentPlayer == 1) ? &g.p1 : &g.p2;
            Player* opp = (g.currentPlayer == 1) ? &g.p2 : &g.p1;

            cout << curr->name << " stops the round!" << endl;
            cout << "Checking points: " << curr->roundPoints << endl;

            if (curr->roundPoints >= 66) {
                int reward = calculateGamePoints(opp->roundPoints);
                curr->gamePoints += reward;
                cout << "CORRECT! " << curr->name << " wins " << reward << " game points." << endl;
            }
            else {
                cout << "WRONG! You do not have 66. Opponent wins 2 game points." << endl;
                opp->gamePoints += 2;
            }

            cout << "=== SCOREBOARD ===" << endl;
            cout << g.p1.name << ": " << g.p1.gamePoints << " | " << g.p2.name << ": " << g.p2.gamePoints << endl;
            cout << "==================" << endl;

            resetRound(g);
            cout << "Round ended. Type 'start' to begin next round." << endl;
        }
        else if (stringsMatch(command, "name")) {
            int id;
            cin >> id;
            if (id == 1) cin >> g.p1.name;
            else if (id == 2) cin >> g.p2.name;
        }
        else if (stringsMatch(command, "rules")) {
            cout << "--- SANTASE RULES ---" << endl;
            cout << "Goal: Reach 66 points." << endl;
            cout << "Values: A=11, 10=10, K=4, Q=3, J=2, 9=0." << endl;
            cout << "Game: First to 11 Game Points wins." << endl;
        }
        else if (stringsMatch(command, "hand")) {
            if (g.currentPlayer == 1) printHand(g.p1);
            else printHand(g.p2);
        }
        else if (stringsMatch(command, "close")) {
            Player* curr = (g.currentPlayer == 1) ? &g.p1 : &g.p2;

            if (!g.isTableEmpty) {
                cout << "You can only close the talon when leading." << endl;
            }
            else if (curr->tricksWon == 0) {
                cout << "You must win a trick first." << endl;
            }
            else if (g.deck.topIndex > 21) {
                cout << "Not enough cards to close." << endl;
            }
            else {
                g.isTalonClosed = true;
                cout << "Talon CLOSED! No more cards will be drawn." << endl;
                cout << "Strict rules are now in effect." << endl;
            }
        }
        else if (stringsMatch(command, "switch")) {
            Player* curr = (g.currentPlayer == 1) ? &g.p1 : &g.p2;

            if (!g.isTableEmpty) {
                cout << "You can only switch 9 when leading!" << endl;
            }
            else if (curr->tricksWon == 0) {
                cout << "You must win a trick first!" << endl;
            }
            else if (g.deck.topIndex > 21) {
                cout << "Not enough cards in deck to switch." << endl;
            }
            else {
                int nineIndex = -1;
                for (int i = 0; i < curr->cardCount; i++) {
                    if (curr->hand[i].suit == g.trumpSuit && curr->hand[i].rank == NINE) {
                        nineIndex = i;
                    }
                }

                if (nineIndex == -1) {
                    cout << "You do not have the 9 of Trumps." << endl;
                }
                else {
                    Card temp = curr->hand[nineIndex];
                    curr->hand[nineIndex] = g.trumpCard;
                    g.trumpCard = temp;

                    g.deck.cards[23] = temp;

                    cout << "You exchanged 9 for the Trump card!" << endl;
                }
            }
        }
        else if (stringsMatch(command, "marriage")) {
            char suitChar;
            cin >> suitChar;

            Player* curr = (g.currentPlayer == 1) ? &g.p1 : &g.p2;

            if (!g.isTableEmpty) {
                cout << "You can only declare marriage when leading!" << endl;
            }
            else if (curr->tricksWon == 0) {
                cout << "You must win a trick first!" << endl;
            }
            else {
                int targetSuit = -1;
                if (suitChar == 'C') targetSuit = 0;
                else if (suitChar == 'D') targetSuit = 1;
                else if (suitChar == 'H') targetSuit = 2;
                else if (suitChar == 'S') targetSuit = 3;

                if (targetSuit == -1) {
                    cout << "Invalid suit." << endl;
                }
                else {
                    bool hasK = false;
                    bool hasQ = false;

                    for (int i = 0; i < curr->cardCount; i++) {
                        if (curr->hand[i].suit == (Suit)targetSuit) {
                            if (curr->hand[i].rank == KING) hasK = true;
                            if (curr->hand[i].rank == QUEEN) hasQ = true;
                        }
                    }

                    if (hasK && hasQ) {
                        int bonus = 20;
                        if (targetSuit == g.trumpSuit) bonus = 40;

                        curr->roundPoints += bonus;
                        cout << "Marriage Declared! +" << bonus << " points." << endl;
                    }
                    else {
                        cout << "No King+Queen in that suit." << endl;
                    }
                }
            }
        }
        else if (stringsMatch(command, "play")) {
            cin >> playIndex;

            Player* curr = (g.currentPlayer == 1) ? &g.p1 : &g.p2;

            if (playIndex < 0 || playIndex >= curr->cardCount) {
                cout << "Invalid card index!" << endl;
            }
            else if (!isValidMove(g, *curr, playIndex)) {
            }
            else {
                Card played = removeCard(*curr, playIndex);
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

                    cout << "Trick: ";
                    printCard(first);
                    cout << " vs ";
                    printCard(second);
                    cout << endl;

                    int winnerCode = determineTrickWinner(first, second, g.trumpSuit);

                    int winnerId = 0;
                    if (g.currentPlayer == 2) {
                        winnerId = (winnerCode == 1) ? 1 : 2;
                    }
                    else {
                        winnerId = (winnerCode == 1) ? 2 : 1;
                    }

                    cout << (winnerId == 1 ? g.p1.name : g.p2.name) << " wins the trick!" << endl;

                    if (winnerId == 1) g.p1.tricksWon++;
                    else g.p2.tricksWon++;

                    int points = getCardPoints(first) + getCardPoints(second);
                    if (winnerId == 1) g.p1.roundPoints += points;
                    else g.p2.roundPoints += points;

                    cout << "Points collected: " << points << endl;

                    if (g.deck.topIndex < 24 && !g.isTalonClosed) {
                        if (winnerId == 1) g.p1.hand[g.p1.cardCount++] = drawCard(g.deck);
                        else g.p2.hand[g.p2.cardCount++] = drawCard(g.deck);

                        if (winnerId == 1) g.p2.hand[g.p2.cardCount++] = drawCard(g.deck);
                        else g.p1.hand[g.p1.cardCount++] = drawCard(g.deck);

                        cout << "Players drew new cards." << endl;
                    }

                    g.isTableEmpty = true;
                    g.currentPlayer = winnerId;

                    if (g.p1.cardCount == 0 && g.p2.cardCount == 0) {
                        cout << "No more cards! Round Over." << endl;

                        if (g.currentPlayer == 1) g.p1.roundPoints += 10;
                        else g.p2.roundPoints += 10;
                        cout << "Last trick bonus (+10) to " << (g.currentPlayer == 1 ? g.p1.name : g.p2.name) << endl;

                        int winnerId = 0;
                        int loserPoints = 0;

                        if (g.p1.roundPoints > g.p2.roundPoints) {
                            winnerId = 1;
                            loserPoints = g.p2.roundPoints;
                        }
                        else {
                            winnerId = 2;
                            loserPoints = g.p1.roundPoints;
                        }

                        int reward = calculateGamePoints(loserPoints);
                        if (winnerId == 1) g.p1.gamePoints += reward;
                        else g.p2.gamePoints += reward;

                        cout << (winnerId == 1 ? g.p1.name : g.p2.name) << " wins the round! (+" << reward << ")" << endl;
                        cout << "Final: " << g.p1.name << " " << g.p1.roundPoints << " - " << g.p2.roundPoints << " " << g.p2.name << endl;
                        cout << "=== SCOREBOARD: " << g.p1.name << " " << g.p1.gamePoints << " | " << g.p2.name << " " << g.p2.gamePoints << " ===" << endl;

                        resetRound(g);
                        cout << "New round ready. Type 'start'." << endl;
                    }
                }
            }
        }
        else if (stringsMatch(command, "save")) {
            char filename[50];
            cin >> filename;

            int len = 0;
            while (filename[len] != '\0') len++;
            filename[len] = '.';
            filename[len + 1] = 't';
            filename[len + 2] = 'x';
            filename[len + 3] = 't';
            filename[len + 4] = '\0';

            ofstream f(filename, ios::binary);
            if (f.is_open()) {
                f.write((char*)&g, sizeof(Game));
                f.close();
                cout << "Game saved successfully to " << filename << endl;
            }
            else {
                cout << "Error saving file." << endl;
            }
        }
        else if (stringsMatch(command, "load")) {
            char filename[50];
            cin >> filename;

            int len = 0;
            while (filename[len] != '\0') len++;
            filename[len] = '.';
            filename[len + 1] = 't';
            filename[len + 2] = 'x';
            filename[len + 3] = 't';
            filename[len + 4] = '\0';

            ifstream f(filename, ios::binary);
            if (f.is_open()) {
                f.read((char*)&g, sizeof(Game));
                f.close();
                cout << "Game loaded successfully from " << filename << endl;

                cout << "--- Game State Restored ---" << endl;
                cout << "Score: " << g.p1.name << " " << g.p1.gamePoints << " - " << g.p2.gamePoints << " " << g.p2.name << endl;
                cout << "Deck Cards: " << (24 - g.deck.topIndex) << endl;
            }
            else {
                cout << "File not found." << endl;
            }
        }
        else if (stringsMatch(command, "quit")) {
            running = false;
        }
        else {
            cout << "Unknown command." << endl;
        }
    }
}