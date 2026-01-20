#include <iostream>
#include <ctime>
#include <cstdlib>
#include "GameUtils.h"

using namespace std;

int main() {
    srand(time(0));

    Game myGame;
    initGame(myGame);
    runGameLoop(myGame);

    return 0;
}