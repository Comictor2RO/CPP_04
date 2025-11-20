#include "CombatSystem.hpp"
#include "Difficulty.hpp"
#include "Boss.hpp"
#include "Utils.hpp"
#include "AMateria.hpp"
#include <iostream>
#include <cstdlib>

CombatSystem::CombatSystem(Character* p, Enemy* e) 
    : player(p), enemy(e), isPlayerTurn(true), turnCount(1)
{
}

CombatSystem::~CombatSystem()
{
    // Nu ștergem player și enemy - sunt gestionați de apelant
}

void CombatSystem::startBattle()
{
    Utils::displayCombatHeader();
    std::cout << "      " << player->getName() << " (Lvl " << player->getLevel() << ") ⚔️  VS ⚔️  " 
              << enemy->getName() << " (Lvl " << enemy->getLevel() << ")!" << std::endl;
    std::cout << "\n";
    
    displayBattleStatus();
    
    // Battle loop
    while (!checkBattleEnd())
    {
        std::cout << "\n━━━━━━━━━━━━ TURN " << turnCount << " ━━━━━━━━━━━━" << std::endl;
        
        if (isPlayerTurn)
        {
            playerTurn();
            if (checkBattleEnd())
                break;
            isPlayerTurn = false;
        }
        else
        {
            enemyTurn();
            if (checkBattleEnd())
                break;
            isPlayerTurn = true;
            turnCount++;
        }
    }
    
    endBattle();
}

void CombatSystem::playerTurn()
{
    std::cout << "\n=== " << player->getName() << "'s Turn ===" << std::endl;
    
    // Verifică dacă e stunned
    if (player->hasStatusEffect("stun"))
    {
        std::cout << player->getName() << " is stunned and cannot act!" << std::endl;
        player->updateStatusEffects();
        return;
    }
    
    // Aplică DoT effects
    player->updateStatusEffects();
    
    if (!player->isAlive())
        return;
    
    // Afișează status
    player->displayHealthBar();
    player->displayManaBar();
    player->displayStatusEffects();
    player->displayInventory();
    
    // Input jucător
    std::cout << "\n⚔️  Choose action:" << std::endl;
    std::cout << "✨ [1-4] Use Materia" << std::endl;
    std::cout << "🔄 [5] Pass Turn (Restore MP)" << std::endl;
    std::cout << "Choice: ";
    
    int choice;
    std::cin >> choice;
    
    if (choice >= 1 && choice <= 4)
    {
        // Convert 1-4 to 0-3 (array index)
        player->use(choice - 1, *enemy);
        
        // Check for boss phase transition
        Boss* boss = dynamic_cast<Boss*>(enemy);
        if (boss)
        {
            boss->checkPhaseTransition();
        }
    }
    else if (choice == 5)
    {
        std::cout << player->getName() << " passes turn and focuses on recovery..." << std::endl;
        
        // Regenerează MP (20% din maxMP sau 15 MP, oricare e mai mare)
        int mpRegen = player->getMaxMP() / 5;  // 20%
        if (mpRegen < 15)
            mpRegen = 15;
        
        player->restoreMP(mpRegen);
        std::cout << "💙 Restored " << mpRegen << " MP!" << std::endl;
    }
    else
    {
        std::cout << "Invalid choice! Turn wasted." << std::endl;
    }
}

void CombatSystem::enemyTurn()
{
    std::cout << "\n=== " << enemy->getName() << "'s Turn ===" << std::endl;
    
    // Verifică dacă e stunned
    if (enemy->hasStatusEffect("stun"))
    {
        std::cout << enemy->getName() << " is stunned and cannot act!" << std::endl;
        enemy->updateStatusEffects();
        return;
    }
    
    // Aplică DoT effects
    enemy->updateStatusEffects();
    
    if (!enemy->isAlive())
        return;
    
    // AI îmbunătățit: verifică MP înainte
    int hpPercent = (enemy->getHP() * 100) / enemy->getMaxHP();
    int mpPercent = (enemy->getMP() * 100) / enemy->getMaxMP();
    int decision = rand() % 100;
    
    // Dacă MP < 30%, pass turn pentru regenerare
    if (mpPercent < 30 && decision < 40)  // 40% șansă să regenereze când MP e jos
    {
        std::cout << enemy->getName() << " passes turn to recover MP..." << std::endl;
        int mpRegen = enemy->getMaxMP() / 5;
        if (mpRegen < 15)
            mpRegen = 15;
        enemy->restoreMP(mpRegen);
        std::cout << "💙 " << enemy->getName() << " restored " << mpRegen << " MP!" << std::endl;
    }
    // Dacă HP < 50% și e norocos, încearcă să se vindece pe sine
    else if (hpPercent < 50 && decision < 20)
    {
        std::cout << enemy->getName() << " tries to heal..." << std::endl;
        // Alege un slot random și încearcă să folosească (va afișa mesaj dacă e gol)
        int slot = rand() % 4;
        enemy->use(slot, *enemy);
    }
    else
    {
        // AI INTELIGENT: Verifică tipul materiei și alege target-ul CORECT
        std::cout << enemy->getName() << " attacks!" << std::endl;
        int slot = rand() % 4;
        
        // Verifică dacă materia există și ce tip are
        AMateria* materia = enemy->getMateriaAt(slot);
        if (materia)
        {
            // Dacă e heal/buff → folosește pe SINE
            // Dacă e damage/debuff → folosește pe PLAYER
            if (materia->isSelfTarget())
            {
                std::cout << enemy->getName() << " uses " << materia->getType() << " on itself!" << std::endl;
                enemy->use(slot, *enemy);
            }
            else
            {
                enemy->use(slot, *player);
            }
        }
        else
        {
            // Slot gol - nu face nimic (se va afișa mesajul implicit)
            enemy->use(slot, *player);
        }
    }
}

void CombatSystem::displayBattleStatus()
{
    std::cout << "\n┌─────────────────────────────────┐" << std::endl;
    std::cout << "│ BATTLE STATUS                   │" << std::endl;
    std::cout << "├─────────────────────────────────┤" << std::endl;
    
    std::cout << "│ " << player->getName() << ":" << std::endl;
    std::cout << "│ ";
    player->displayHealthBar();
    std::cout << "│ ";
    player->displayManaBar();
    
    std::cout << "├─────────────────────────────────┤" << std::endl;
    
    std::cout << "│ " << enemy->getName() << ":" << std::endl;
    std::cout << "│ ";
    enemy->displayHealthBar();
    std::cout << "│ ";
    enemy->displayManaBar();
    
    std::cout << "└─────────────────────────────────┘\n" << std::endl;
}

bool CombatSystem::checkBattleEnd()
{
    if (!player->isAlive())
    {
        std::cout << "\n" << player->getName() << " has been defeated!" << std::endl;
        return true;
    }
    
    if (!enemy->isAlive())
    {
        std::cout << "\n" << enemy->getName() << " has been defeated!" << std::endl;
        return true;
    }
    
    return false;
}

void CombatSystem::endBattle()
{
    std::cout << "\n";
    
    if (player->isAlive())
    {
        // === VICTORY ===
        Utils::displayVictoryScreen();
        
        // Calculează rewards (BALANCED - crescut cu ~40%)
        int baseGold = 70 + (enemy->getDifficulty() * 30);
        int baseXP = 45 + (enemy->getDifficulty() * 30);
        
        // Apply difficulty multipliers
        int goldReward = (int)(baseGold * DifficultyManager::getGoldMultiplier());
        int xpReward = (int)(baseXP * DifficultyManager::getXPMultiplier());
        
        std::cout << "\nRewards:" << std::endl;
        std::cout << "  💰 Gold: +" << goldReward << std::endl;
        std::cout << "  ⭐ XP: +" << xpReward << std::endl;
        
        player->addGold(goldReward);
        player->gainExperience(xpReward);
        
        // Afișează stats finale
        std::cout << "\n=== Final Status ===" << std::endl;
        std::cout << "HP: " << player->getHP() << "/" << player->getMaxHP() << std::endl;
        std::cout << "MP: " << player->getMP() << "/" << player->getMaxMP() << std::endl;
        std::cout << "Gold: " << player->getGold() << std::endl;
        std::cout << "Level: " << player->getLevel() << " (XP: " << player->getExperience() << "/" << player->getXPNeeded() << ")" << std::endl;
        
        // Clear status effects după battle
        player->clearAllStatusEffects();
        player->cleanFloor();
        
        // Pauză înainte de a reveni la meniu
        Utils::pressEnterToContinue();
    }
    else
    {
        // === DEFEAT ===
        Utils::displayGameOverScreen();
        
        std::cout << "Don't give up! You can try again." << std::endl;
        std::cout << "\nYour status has been restored for another attempt." << std::endl;
        
        // Resetează HP/MP pentru următoarea încercare
        player->heal(player->getMaxHP());
        player->restoreMP(player->getMaxMP());
        player->clearAllStatusEffects();
        
        std::cout << "\n✓ HP/MP fully restored!" << std::endl;
        
        // Pauză înainte de a reveni la meniu
        Utils::pressEnterToContinue();
    }
}

