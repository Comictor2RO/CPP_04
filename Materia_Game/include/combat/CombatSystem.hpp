#ifndef COMBATSYSTEM_HPP
#define COMBATSYSTEM_HPP

#include "Character.hpp"
#include "Enemy.hpp"

class CombatSystem
{
private:
    Character* player;
    Enemy* enemy;
    bool isPlayerTurn;
    int turnCount;

public:
    CombatSystem(Character* p, Enemy* e);
    ~CombatSystem();

    void startBattle();
    void playerTurn();
    void enemyTurn();
    void displayBattleStatus();
    bool checkBattleEnd();
    void endBattle();
};

#endif


