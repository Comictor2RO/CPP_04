#ifndef DIFFICULTY_HPP
#define DIFFICULTY_HPP

enum Difficulty
{
    EASY = 0,
    NORMAL = 1,
    HARD = 2
};

class DifficultyManager
{
public:
    static Difficulty currentDifficulty;
    
    static float getEnemyHPMultiplier();
    static float getEnemyDamageMultiplier();
    static float getShopPriceMultiplier();
    static float getXPMultiplier();
    static float getGoldMultiplier();
    
    static const char* getDifficultyName();
    static const char* getDifficultyDescription();
};

#endif


