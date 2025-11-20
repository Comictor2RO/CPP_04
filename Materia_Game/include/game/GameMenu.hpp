#ifndef GAMEMENU_HPP
#define GAMEMENU_HPP

#include "Character.hpp"
#include "Enemy.hpp"
#include "MateriaSource.hpp"
#include "Shop.hpp"
#include "MateriaRecipe.hpp"
#include "CombatSystem.hpp"
#include "Achievement.hpp"

class GameMenu
{
private:
    Character* player;
    IMateriaSource* source;
    Shop* shop;
    MateriaRecipe* recipes;
    AchievementManager* achievements;
    bool isRunning;
    int battlesWon;

public:
    GameMenu();
    ~GameMenu();

    void start();
    void mainMenu();
    void selectDifficulty();
    void createCharacter();
    void startPvEBattle();
    void startBossBattle();
    void openShop();
    void manageInventory();
    void craftingMenu();
    void displayCharacterStats();
    void viewAchievements();
    Enemy* createRandomEnemy();
    void initMateriaSource();
};

#endif

