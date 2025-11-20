#include "Enemy.hpp"
#include "Difficulty.hpp"
#include "Ice.hpp"
#include "Fire.hpp"
#include "Lightning.hpp"
#include "Poison.hpp"
#include "Shield.hpp"
#include "Cure.hpp"
#include <cstdlib>

Enemy::Enemy(std::string const &type, int difficulty) 
    : Character(type), difficultyLevel(difficulty), enemyType(type)
{
    initEnemyStats();
}

Enemy::Enemy(const Enemy &other) 
    : Character(other), difficultyLevel(other.difficultyLevel), enemyType(other.enemyType)
{
}

Enemy &Enemy::operator=(const Enemy &other)
{
    if (this != &other)
    {
        Character::operator=(other);
        difficultyLevel = other.difficultyLevel;
        enemyType = other.enemyType;
    }
    return *this;
}

Enemy::~Enemy()
{
}

void Enemy::initEnemyStats()
{
    // ===== TIER 1: Level 1-4 (Starter enemies) =====
    if (enemyType == "Goblin")
    {
        maxHP = 80 + (difficultyLevel * 8);
        currentHP = maxHP;
        maxMP = 25 + (difficultyLevel * 3);
        currentMP = maxMP;
        attack = 6 + difficultyLevel;
        defense = 2 + difficultyLevel;
        magicPower = 4 + difficultyLevel;
        gold = 25 + (difficultyLevel * 8);
        level = difficultyLevel;
        
        equip(new Ice());
        equip(new Ice());
        equip(new Ice());
        equip(new Ice());
    }
    else if (enemyType == "Wolf")
    {
        maxHP = 70 + (difficultyLevel * 7);
        currentHP = maxHP;
        maxMP = 20 + (difficultyLevel * 3);
        currentMP = maxMP;
        attack = 8 + difficultyLevel;
        defense = 1 + difficultyLevel;
        magicPower = 3 + difficultyLevel;
        gold = 20 + (difficultyLevel * 7);
        level = difficultyLevel;
        
        equip(new Ice());
        equip(new Ice());
        equip(new Ice());
        equip(new Ice());
    }
    // ===== TIER 2: Level 5-9 (Fire unlocked) =====
    else if (enemyType == "Orc")
    {
        maxHP = 110 + (difficultyLevel * 12);
        currentHP = maxHP;
        maxMP = 35 + (difficultyLevel * 4);
        currentMP = maxMP;
        attack = 10 + difficultyLevel;
        defense = 4 + difficultyLevel;
        magicPower = 6 + difficultyLevel;
        gold = 50 + (difficultyLevel * 12);
        level = difficultyLevel;
        
        equip(new Fire());
        equip(new Ice());
        equip(new Fire());
        equip(new Ice());
    }
    else if (enemyType == "Dark Elf")
    {
        maxHP = 95 + (difficultyLevel * 10);
        currentHP = maxHP;
        maxMP = 45 + (difficultyLevel * 5);
        currentMP = maxMP;
        attack = 8 + difficultyLevel;
        defense = 3 + difficultyLevel;
        magicPower = 10 + difficultyLevel;
        gold = 55 + (difficultyLevel * 13);
        level = difficultyLevel;
        
        equip(new Fire());
        equip(new Fire());
        equip(new Ice());
        equip(new Fire());
    }
    // ===== TIER 3: Level 10-24 (Shield unlocked) =====
    else if (enemyType == "Troll")
    {
        maxHP = 140 + (difficultyLevel * 15);
        currentHP = maxHP;
        maxMP = 40 + (difficultyLevel * 4);
        currentMP = maxMP;
        attack = 14 + difficultyLevel;
        defense = 8 + difficultyLevel;
        magicPower = 5 + difficultyLevel;
        gold = 75 + (difficultyLevel * 15);
        level = difficultyLevel;
        
        equip(new Fire());
        equip(new Ice());
        equip(new Fire());
        equip(new Cure());
    }
    else if (enemyType == "Dark Mage")
    {
        maxHP = 115 + (difficultyLevel * 12);
        currentHP = maxHP;
        maxMP = 60 + (difficultyLevel * 6);
        currentMP = maxMP;
        attack = 9 + difficultyLevel;
        defense = 5 + difficultyLevel;
        magicPower = 15 + difficultyLevel;
        gold = 85 + (difficultyLevel * 17);
        level = difficultyLevel;
        
        equip(new Fire());
        equip(new Fire());
        equip(new Ice());
        equip(new Cure());
    }
    // ===== TIER 4: Level 25-44 (Poison unlocked) =====
    else if (enemyType == "Vampire")
    {
        maxHP = 160 + (difficultyLevel * 16);
        currentHP = maxHP;
        maxMP = 70 + (difficultyLevel * 7);
        currentMP = maxMP;
        attack = 16 + difficultyLevel;
        defense = 7 + difficultyLevel;
        magicPower = 18 + difficultyLevel;
        gold = 110 + (difficultyLevel * 20);
        level = difficultyLevel;
        
        equip(new Poison());
        equip(new Fire());
        equip(new Poison());
        equip(new Cure());
    }
    else if (enemyType == "Werewolf")
    {
        maxHP = 175 + (difficultyLevel * 18);
        currentHP = maxHP;
        maxMP = 55 + (difficultyLevel * 5);
        currentMP = maxMP;
        attack = 20 + difficultyLevel;
        defense = 6 + difficultyLevel;
        magicPower = 12 + difficultyLevel;
        gold = 100 + (difficultyLevel * 18);
        level = difficultyLevel;
        
        equip(new Poison());
        equip(new Fire());
        equip(new Poison());
        equip(new Ice());
    }
    // ===== TIER 5: Level 45-74 (Cure unlocked) =====
    else if (enemyType == "Demon")
    {
        maxHP = 200 + (difficultyLevel * 20);
        currentHP = maxHP;
        maxMP = 90 + (difficultyLevel * 9);
        currentMP = maxMP;
        attack = 22 + difficultyLevel;
        defense = 10 + difficultyLevel;
        magicPower = 25 + difficultyLevel;
        gold = 140 + (difficultyLevel * 25);
        level = difficultyLevel;
        
        equip(new Fire());
        equip(new Poison());
        equip(new Fire());
        equip(new Cure());
    }
    else if (enemyType == "Lich")
    {
        maxHP = 180 + (difficultyLevel * 18);
        currentHP = maxHP;
        maxMP = 110 + (difficultyLevel * 11);
        currentMP = maxMP;
        attack = 18 + difficultyLevel;
        defense = 8 + difficultyLevel;
        magicPower = 30 + difficultyLevel;
        gold = 150 + (difficultyLevel * 27);
        level = difficultyLevel;
        
        equip(new Poison());
        equip(new Poison());
        equip(new Fire());
        equip(new Cure());
    }
    // ===== TIER 6: Level 75+ (Lightning unlocked) =====
    else if (enemyType == "Dragon")
    {
        maxHP = 250 + (difficultyLevel * 25);
        currentHP = maxHP;
        maxMP = 120 + (difficultyLevel * 12);
        currentMP = maxMP;
        attack = 28 + difficultyLevel;
        defense = 15 + difficultyLevel;
        magicPower = 35 + difficultyLevel;
        gold = 200 + (difficultyLevel * 35);
        level = difficultyLevel;
        
        equip(new Lightning());
        equip(new Fire());
        equip(new Poison());
        equip(new Cure());
    }
    else if (enemyType == "Elder Dragon")
    {
        maxHP = 300 + (difficultyLevel * 30);
        currentHP = maxHP;
        maxMP = 150 + (difficultyLevel * 15);
        currentMP = maxMP;
        attack = 32 + difficultyLevel;
        defense = 18 + difficultyLevel;
        magicPower = 40 + difficultyLevel;
        gold = 250 + (difficultyLevel * 40);
        level = difficultyLevel;
        
        equip(new Lightning());
        equip(new Lightning());
        equip(new Fire());
        equip(new Cure());
    }
    else
    {
        // Default enemy (fallback)
        maxHP = 80;
        currentHP = maxHP;
        maxMP = 40;
        currentMP = maxMP;
        attack = 10;
        defense = 5;
        magicPower = 12;
        gold = 40;
        level = difficultyLevel;
        
        equip(new Ice());
        equip(new Ice());
        equip(new Ice());
        equip(new Ice());
    }
    
    // DIFFICULTY SCALING (aplică la sfârșit pentru TOȚI inamicii)
    float hpMult = DifficultyManager::getEnemyHPMultiplier();
    float dmgMult = DifficultyManager::getEnemyDamageMultiplier();
    
    maxHP = (int)(maxHP * hpMult);
    currentHP = maxHP;
    attack = (int)(attack * dmgMult);
    magicPower = (int)(magicPower * dmgMult);
}

AMateria* Enemy::chooseAction()
{
    // AI simplu: alege o materie random din inventory
    // Prioritate: atacă dacă HP > 50%, vindecă dacă HP < 30%, altfel atacă
    
    int hpPercent = (currentHP * 100) / maxHP;
    
    // Dacă HP < 30%, încearcă să se vindece
    if (hpPercent < 30)
    {
        // Caută Cure în inventory
        for (int i = 0; i < 4; ++i)
        {
            // Nu putem accesa direct inventory, deci returnăm NULL
            // și lăsăm CombatSystem să decidă
        }
    }
    
    // Altfel, atacă cu o materie random
    // Returnăm NULL și lăsăm CombatSystem să aleagă
    return NULL;
}

int Enemy::getDifficulty() const
{
    return difficultyLevel;
}

std::string const &Enemy::getEnemyType() const
{
    return enemyType;
}

