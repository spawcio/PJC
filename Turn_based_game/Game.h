

#ifndef UNTITLED6_GAME_H
#define UNTITLED6_GAME_H

#include "iostream"
#include "Creatures.h"
#include "Player.h"
class Game {
public:
    std::vector<Creatures>creatures;
    Game();

    void diffChoice();

    void initialize();

    static void battleScreen(Player pl1, Player pl2);

    int getEnemyDiff() const;

    void roundOver(const std::vector<Creatures>& v);

    bool inGame=true;
    int gmcnt=0;
    int wins=0;
    int enemyDiff;
};


#endif //UNTITLED6_GAME_H
