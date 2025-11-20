#include "Boss.hpp"
#include "Difficulty.hpp"
#include "Ice.hpp"
#include "Fire.hpp"
#include "Lightning.hpp"
#include "Poison.hpp"
#include "Cure.hpp"
#include <iostream>

Boss::Boss(std::string const &type, int difficulty) 
    : Enemy(type, difficulty), phase(1), phase2Triggered(false), phase3Triggered(false)
{
    // Salvează HP original pentru phase tracking
    originalMaxHP = maxHP;
    
    // Bosses au HP foarte mare
    initBossStats();
}

Boss::Boss(const Boss &other) 
    : Enemy(other), phase(other.phase), originalMaxHP(other.originalMaxHP),
      phase2Triggered(other.phase2Triggered), phase3Triggered(other.phase3Triggered)
{
}

Boss &Boss::operator=(const Boss &other)
{
    if (this != &other)
    {
        Enemy::operator=(other);
        phase = other.phase;
        originalMaxHP = other.originalMaxHP;
        phase2Triggered = other.phase2Triggered;
        phase3Triggered = other.phase3Triggered;
    }
    return *this;
}

Boss::~Boss()
{
}

void Boss::initBossStats()
{
    // Bosses au 3x HP și stats mai mari
    maxHP = maxHP * 3;
    currentHP = maxHP;
    originalMaxHP = maxHP;
    
    attack = (int)(attack * 1.3f);
    defense = (int)(defense * 1.3f);
    magicPower = (int)(magicPower * 1.5f);
    
    // Rewards mai mari
    gold = gold * 3;
    
    std::cout << "\n⚠️  BOSS BATTLE! ⚠️" << std::endl;
    std::cout << "This enemy is much stronger than normal!" << std::endl;
}

void Boss::checkPhaseTransition()
{
    int hpPercent = (currentHP * 100) / originalMaxHP;
    
    // Phase 2: 50% HP
    if (hpPercent <= 50 && !phase2Triggered && phase == 1)
    {
        phase = 2;
        phase2Triggered = true;
        announcePhase();
        
        // Phase 2 power boost
        attack = (int)(attack * 1.2f);
        magicPower = (int)(magicPower * 1.2f);
        
        std::cout << "💢 " << name << " becomes ENRAGED!" << std::endl;
        std::cout << "⚡ Attack and Magic Power increased!" << std::endl;
    }
    // Phase 3: 25% HP
    else if (hpPercent <= 25 && !phase3Triggered && phase == 2)
    {
        phase = 3;
        phase3Triggered = true;
        announcePhase();
        
        // Phase 3 - desperate power
        attack = (int)(attack * 1.3f);
        magicPower = (int)(magicPower * 1.3f);
        
        std::cout << "🔥 " << name << " enters DESPERATE MODE!" << std::endl;
        std::cout << "⚡ MASSIVE power boost!" << std::endl;
    }
}

void Boss::announcePhase()
{
    std::cout << "\n╔═══════════════════════════════╗" << std::endl;
    std::cout << "║     ⚔️  PHASE " << phase << " BEGINS! ⚔️     ║" << std::endl;
    std::cout << "╚═══════════════════════════════╝\n" << std::endl;
}

int Boss::getPhase() const
{
    return phase;
}


