#include "Difficulty.hpp"

// Initialize static member
Difficulty DifficultyManager::currentDifficulty = NORMAL;

float DifficultyManager::getEnemyHPMultiplier()
{
    switch (currentDifficulty)
    {
        case EASY:   return 0.7f;   // -30% HP
        case NORMAL: return 1.0f;   // Normal
        case HARD:   return 1.5f;   // +50% HP
        default:     return 1.0f;
    }
}

float DifficultyManager::getEnemyDamageMultiplier()
{
    switch (currentDifficulty)
    {
        case EASY:   return 0.7f;   // -30% damage
        case NORMAL: return 1.0f;   // Normal
        case HARD:   return 1.5f;   // +50% damage
        default:     return 1.0f;
    }
}

float DifficultyManager::getShopPriceMultiplier()
{
    switch (currentDifficulty)
    {
        case EASY:   return 0.75f;  // -25% prices
        case NORMAL: return 1.0f;   // Normal
        case HARD:   return 1.25f;  // +25% prices
        default:     return 1.0f;
    }
}

float DifficultyManager::getXPMultiplier()
{
    switch (currentDifficulty)
    {
        case EASY:   return 0.8f;   // -20% XP
        case NORMAL: return 1.0f;   // Normal
        case HARD:   return 1.5f;   // +50% XP
        default:     return 1.0f;
    }
}

float DifficultyManager::getGoldMultiplier()
{
    switch (currentDifficulty)
    {
        case EASY:   return 1.1f;   // +10% gold
        case NORMAL: return 1.0f;   // Normal
        case HARD:   return 1.75f;  // +75% gold
        default:     return 1.0f;
    }
}

const char* DifficultyManager::getDifficultyName()
{
    switch (currentDifficulty)
    {
        case EASY:   return "EASY";
        case NORMAL: return "NORMAL";
        case HARD:   return "HARD";
        default:     return "UNKNOWN";
    }
}

const char* DifficultyManager::getDifficultyDescription()
{
    switch (currentDifficulty)
    {
        case EASY:
            return "Relaxed gameplay - Weaker enemies, cheaper shop";
        case NORMAL:
            return "Balanced experience - Standard difficulty";
        case HARD:
            return "Challenging gameplay - Stronger enemies, better rewards";
        default:
            return "";
    }
}


