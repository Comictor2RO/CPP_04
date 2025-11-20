#include "GameMenu.hpp"
#include "Difficulty.hpp"
#include "Boss.hpp"
#include "Utils.hpp"
#include "Ice.hpp"
#include "Fire.hpp"
#include "Lightning.hpp"
#include "Poison.hpp"
#include "Shield.hpp"
#include "Cure.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>

GameMenu::GameMenu() : player(NULL), source(NULL), shop(NULL), recipes(NULL), achievements(NULL), isRunning(true), battlesWon(0)
{
    srand(time(0));
    achievements = new AchievementManager();
}

GameMenu::~GameMenu()
{
    if (player)
        delete player;
    if (shop)
        delete shop;
    if (recipes)
        delete recipes;
    if (source)
        delete source;
    if (achievements)
        delete achievements;
}

void GameMenu::start()
{
    Utils::clearScreen();
    Utils::displayASCIIArt();
    std::cout << "    Welcome to the Materia Combat System!" << std::endl;
    std::cout << "       A turn-based RPG with magic combat." << std::endl;
    std::cout << "\n";
    
    Utils::pressEnterToContinue();
    
    // Initialize systems
    initMateriaSource();
    shop = new Shop(source);
    recipes = new MateriaRecipe();
    
    // Create character
    createCharacter();
    
    // Main game loop
    while (isRunning)
    {
        mainMenu();
    }
    
    std::cout << "\nThank you for playing!" << std::endl;
}

void GameMenu::mainMenu()
{
    Utils::clearScreen();
    
    std::cout << "\n╔════════════════════════════════════╗" << std::endl;
    std::cout << "║  ⚔️  MATERIA COMBAT SYSTEM ✨       ║" << std::endl;
    std::cout << "╠════════════════════════════════════╣" << std::endl;
    std::cout << "║  [1] ⚔️  Start PvE Battle          ║" << std::endl;
    std::cout << "║  [2] 👹 Boss Challenge             ║" << std::endl;
    std::cout << "║  [3] 🏪 Materia Shop               ║" << std::endl;
    std::cout << "║  [4] 🎒 Inventory Management       ║" << std::endl;
    std::cout << "║  [5] 🔨 Crafting Station           ║" << std::endl;
    std::cout << "║  [6] 📊 Character Stats            ║" << std::endl;
    std::cout << "║  [7] 🏆 Achievements               ║" << std::endl;
    std::cout << "║  [8] 🚪 Exit Game                  ║" << std::endl;
    std::cout << "╚════════════════════════════════════╝" << std::endl;
    
    if (player)
    {
        std::cout << "\n" << player->getName() << " | Level: " << player->getLevel() 
                  << " | HP: " << player->getHP() << "/" << player->getMaxHP()
                  << " | MP: " << player->getMP() << "/" << player->getMaxMP()
                  << " | Gold: " << player->getGold() << std::endl;
    }
    
    std::cout << "\nEnter choice: ";
    int choice;
    std::cin >> choice;
    
    switch (choice)
    {
        case 1:
            startPvEBattle();
            break;
        case 2:
            startBossBattle();
            break;
        case 3:
            openShop();
            break;
        case 4:
            manageInventory();
            break;
        case 5:
            craftingMenu();
            break;
        case 6:
            displayCharacterStats();
            break;
        case 7:
            viewAchievements();
            break;
        case 8:
            if (Utils::confirmAction("Are you sure you want to exit?"))
                isRunning = false;
            break;
        default:
            std::cout << "Invalid choice!" << std::endl;
            Utils::pressEnterToContinue();
    }
}

void GameMenu::selectDifficulty()
{
    Utils::clearScreen();
    
    std::cout << "\n╔════════════════════════════════════╗" << std::endl;
    std::cout << "║      DIFFICULTY SELECTION          ║" << std::endl;
    std::cout << "╠════════════════════════════════════╣" << std::endl;
    std::cout << "║ [1] EASY                           ║" << std::endl;
    std::cout << "║     • Enemies: -30% HP/Damage      ║" << std::endl;
    std::cout << "║     • Shop: -25% prices            ║" << std::endl;
    std::cout << "║     • Rewards: +10% gold, -20% XP  ║" << std::endl;
    std::cout << "╠════════════════════════════════════╣" << std::endl;
    std::cout << "║ [2] NORMAL (Recommended)           ║" << std::endl;
    std::cout << "║     • Balanced experience          ║" << std::endl;
    std::cout << "╠════════════════════════════════════╣" << std::endl;
    std::cout << "║ [3] HARD                           ║" << std::endl;
    std::cout << "║     • Enemies: +50% HP/Damage      ║" << std::endl;
    std::cout << "║     • Shop: +25% prices            ║" << std::endl;
    std::cout << "║     • Rewards: +75% gold, +50% XP  ║" << std::endl;
    std::cout << "╚════════════════════════════════════╝" << std::endl;
    
    std::cout << "\nSelect difficulty [1-3]: ";
    int choice;
    std::cin >> choice;
    
    switch (choice)
    {
        case 1:
            DifficultyManager::currentDifficulty = EASY;
            break;
        case 2:
            DifficultyManager::currentDifficulty = NORMAL;
            break;
        case 3:
            DifficultyManager::currentDifficulty = HARD;
            break;
        default:
            std::cout << "Invalid choice, defaulting to NORMAL." << std::endl;
            DifficultyManager::currentDifficulty = NORMAL;
    }
    
    std::cout << "\n✓ Difficulty set to: " << DifficultyManager::getDifficultyName() << std::endl;
    std::cout << DifficultyManager::getDifficultyDescription() << std::endl;
    Utils::pressEnterToContinue();
}

void GameMenu::createCharacter()
{
    // DIFFICULTY SELECTION FIRST
    selectDifficulty();
    
    Utils::clearScreen();
    Utils::displayHeader("CHARACTER CREATION");
    
    std::cout << "Enter your character name: ";
    std::string name;
    std::cin >> name;
    
    player = new Character(name);
    
    std::cout << "\n✓ Character created successfully!" << std::endl;
    player->displayStats();
    
    // Give starting equipment - doar Ice materia
    std::cout << "\nStarting equipment:" << std::endl;
    player->equip(source->createMateria("ice"));
    std::cout << "✓ Equipped Ice materia!" << std::endl;
    std::cout << "\n💡 TIP: Unlock new materia by leveling up!" << std::endl;
    std::cout << "   • Fire unlocks at Level 5" << std::endl;
    std::cout << "   • Shield unlocks at Level 10" << std::endl;
    std::cout << "   • More powerful materia at higher levels!" << std::endl;
    
    Utils::pressEnterToContinue();
}

void GameMenu::startPvEBattle()
{
    Utils::clearScreen();
    Utils::displayHeader("PVE BATTLE");
    
    if (!player->isAlive())
    {
        std::cout << "Your character is dead! Restoring..." << std::endl;
        player->heal(player->getMaxHP());
        player->restoreMP(player->getMaxMP());
    }
    
    // Create enemy
    Enemy* enemy = createRandomEnemy();
    
    // Start combat direct (fără mesaj intermediar)
    CombatSystem* combat = new CombatSystem(player, enemy);
    combat->startBattle();
    
    // Check if player won
    if (enemy->getHP() <= 0 && player->getHP() > 0)
    {
        battlesWon++;
        achievements->checkAchievement("first_blood", battlesWon);
        achievements->checkAchievement("warrior", battlesWon);
        achievements->checkAchievement("veteran", battlesWon);
        achievements->checkAchievement("legend", battlesWon);
        
        // Level achievements
        achievements->checkAchievement("novice", player->getLevel());
        achievements->checkAchievement("expert", player->getLevel());
        achievements->checkAchievement("master", player->getLevel());
        achievements->checkAchievement("grandmaster", player->getLevel());
        
        // Gold achievements
        achievements->checkAchievement("rich", player->getGold());
        achievements->checkAchievement("millionaire", player->getGold());
    }
    
    delete combat;
    delete enemy;
    
    // Note: pressEnterToContinue este acum în CombatSystem::endBattle()
    // pentru a afișa mesajul de victory/defeat înainte
}

void GameMenu::openShop()
{
    Utils::clearScreen();
    
    shop->displayShop();
    std::cout << "\nYour gold: " << player->getGold() << std::endl;
    
    std::cout << "\n[1-6] Buy materia | [0] Back" << std::endl;
    std::cout << "Choice: ";
    
    int choice;
    std::cin >> choice;
    
    if (choice == 0)
        return;
    
    std::string types[] = {"ice", "fire", "lightning", "poison", "shield", "cure"};
    
    if (choice >= 1 && choice <= 6)
    {
        AMateria* bought = shop->buyMateria(types[choice-1], player);
        if (bought)
        {
            player->equip(bought);
            std::cout << "✓ Equipped to inventory!" << std::endl;
        }
    }
    
    Utils::pressEnterToContinue();
}

void GameMenu::manageInventory()
{
    Utils::clearScreen();
    Utils::displayHeader("INVENTORY MANAGEMENT");
    
    player->displayInventory();
    player->displayFloor();
    
    std::cout << "\n[1] ❌ Unequip Materia" << std::endl;
    std::cout << "[2] ➕ Equip from Floor" << std::endl;
    std::cout << "[3] 🧹 Clean Floor" << std::endl;
    std::cout << "[4] ⬆️  Upgrade Materia" << std::endl;
    std::cout << "[0] 🔙 Back" << std::endl;
    std::cout << "Choice: ";
    
    int choice;
    std::cin >> choice;
    
    if (choice == 1)
    {
        std::cout << "Enter slot to unequip (1-4): ";
        int slot;
        std::cin >> slot;
        if (slot >= 1 && slot <= 4)
        {
            player->unequip(slot - 1);  // Convert to 0-3
            std::cout << "✓ Unequipped!" << std::endl;
        }
        else
        {
            std::cout << "❌ Invalid slot!" << std::endl;
        }
    }
    else if (choice == 2)
    {
        if (player->getFloorSize() > 0)
        {
            std::cout << "Enter floor index to pick: ";
            int idx;
            std::cin >> idx;
            AMateria* picked = player->pickFromFloor(idx);
            if (picked)
            {
                player->equip(picked);
                std::cout << "✓ Equipped!" << std::endl;
            }
        }
        else
        {
            std::cout << "Floor is empty!" << std::endl;
        }
    }
    else if (choice == 3)
    {
        if (Utils::confirmAction("Clean all materia from floor?"))
        {
            player->cleanFloor();
        }
    }
    else if (choice == 4)
    {
        // Upgrade Materia
        std::cout << "\n=== UPGRADE MATERIA ===" << std::endl;
        player->displayInventory();
        
        std::cout << "\nEnter slot to upgrade (1-4): ";
        int slot;
        std::cin >> slot;
        
        if (slot < 1 || slot > 4)
        {
            std::cout << "❌ Invalid slot!" << std::endl;
            Utils::pressEnterToContinue();
            return;
        }
        
        AMateria* mat = player->getMateriaAt(slot - 1);  // Convert to 0-3
        if (!mat)
        {
            std::cout << "❌ No materia in that slot!" << std::endl;
        }
        else if (!mat->canUpgrade())
        {
            std::cout << "❌ " << mat->getType() << " is already at MAX LEVEL (" 
                      << mat->getLevel() << "/" << mat->getMaxLevel() << ")!" << std::endl;
        }
        else
        {
            int cost = mat->getUpgradeCost();
            std::cout << "\n📊 UPGRADE INFO:" << std::endl;
            std::cout << "Materia: " << mat->getType() << std::endl;
            std::cout << "Current Level: " << mat->getLevel() << "/" << mat->getMaxLevel() << std::endl;
            std::cout << "Next Level: " << (mat->getLevel() + 1) << std::endl;
            std::cout << "Cost: " << cost << " gold" << std::endl;
            std::cout << "Your gold: " << player->getGold() << std::endl;
            
            std::cout << "\n💡 BENEFITS:" << std::endl;
            std::cout << "  • -10% Mana Cost" << std::endl;
            std::cout << "  • +20% Power" << std::endl;
            
            if (player->getGold() < cost)
            {
                std::cout << "\n❌ Not enough gold!" << std::endl;
            }
            else if (Utils::confirmAction("Upgrade this materia?"))
            {
                player->spendGold(cost);
                mat->upgrade();
                
                std::cout << "\n✨ UPGRADE SUCCESS! ✨" << std::endl;
                std::cout << "✅ " << mat->getType() << " upgraded to Level " << mat->getLevel() << "!" << std::endl;
                std::cout << "📉 Mana: " << mat->getManaCost() << " MP" << std::endl;
                std::cout << "📈 Power: " << mat->getPower() << std::endl;
                
                // Achievement tracking pentru upgrade
                achievements->incrementProgress("master_crafter", 1);
            }
        }
    }
    
    Utils::pressEnterToContinue();
}

void GameMenu::craftingMenu()
{
    Utils::clearScreen();
    Utils::displayHeader("CRAFTING STATION");
    
    recipes->displayRecipes();
    player->displayInventory();
    
    std::cout << "\n[1] Craft Materia | [0] Back" << std::endl;
    std::cout << "Choice: ";
    
    int choice;
    std::cin >> choice;
    
    if (choice == 1)
    {
        std::cout << "Enter first materia slot (1-4): ";
        int slot1;
        std::cin >> slot1;
        
        std::cout << "Enter second materia slot (1-4): ";
        int slot2;
        std::cin >> slot2;
        
        // Validare slots
        if (slot1 < 1 || slot1 > 4 || slot2 < 1 || slot2 > 4)
        {
            std::cout << "❌ Invalid slot numbers! Must be 1-4." << std::endl;
            Utils::pressEnterToContinue();
            return;
        }
        
        if (slot1 == slot2)
        {
            std::cout << "❌ Cannot use the same slot twice!" << std::endl;
            Utils::pressEnterToContinue();
            return;
        }
        
        // Verifică dacă sloturile au materia (convert to 0-3)
        AMateria* mat1 = player->getMateriaAt(slot1 - 1);
        AMateria* mat2 = player->getMateriaAt(slot2 - 1);
        
        if (!mat1 || !mat2)
        {
            std::cout << "❌ One or both slots are empty!" << std::endl;
            Utils::pressEnterToContinue();
            return;
        }
        
        // Verifică dacă există recipe
        if (!recipes->canCraft(mat1->getType(), mat2->getType()))
        {
            std::cout << "❌ No recipe found for " << mat1->getType() 
                      << " + " << mat2->getType() << "!" << std::endl;
            std::cout << "💡 Check the recipe list above for valid combinations." << std::endl;
            Utils::pressEnterToContinue();
            return;
        }
        
        // CRAFTING!
        std::cout << "\n🔨 Crafting " << mat1->getType() << " + " << mat2->getType() << "..." << std::endl;
        
        // Remove materia din inventory (convert to 0-3, IMPORTANT: nu le delete!)
        AMateria* ingredient1 = player->removeMateria(slot1 - 1);
        AMateria* ingredient2 = player->removeMateria(slot2 - 1);
        
        // Craft (recipes->craft va face delete pe ingrediente)
        AMateria* result = recipes->craft(ingredient1, ingredient2);
        
        if (result)
        {
            std::cout << "✨ SUCCESS! Created " << result->getType() << "!" << std::endl;
            std::cout << "📋 " << result->getDescription() << std::endl;
            
            // Echipează rezultatul
            player->equip(result);
            std::cout << "✓ Equipped new materia!" << std::endl;
        }
        else
        {
            std::cout << "❌ Crafting failed!" << std::endl;
        }
    }
    
    Utils::pressEnterToContinue();
}

void GameMenu::displayCharacterStats()
{
    Utils::clearScreen();
    player->displayStats();
    player->displayInventory();
    player->displayStatusEffects();
    
    Utils::pressEnterToContinue();
}

Enemy* GameMenu::createRandomEnemy()
{
    int playerLevel = player->getLevel();
    std::string enemyType;
    
    // Alege enemy bazat pe player level (PROGRESSIVE TIER SYSTEM)
    if (playerLevel < 5)
    {
        // TIER 1: Level 1-4 (Starter)
        std::string tier1[] = {"Goblin", "Wolf"};
        enemyType = tier1[Utils::getRandomNumber(0, 1)];
    }
    else if (playerLevel < 10)
    {
        // TIER 2: Level 5-9 (+ previous tier)
        std::string tier2[] = {"Goblin", "Wolf", "Orc", "Dark Elf"};
        enemyType = tier2[Utils::getRandomNumber(0, 3)];
    }
    else if (playerLevel < 25)
    {
        // TIER 3: Level 10-24 (+ previous tier)
        std::string tier3[] = {"Orc", "Dark Elf", "Troll", "Dark Mage"};
        enemyType = tier3[Utils::getRandomNumber(0, 3)];
    }
    else if (playerLevel < 45)
    {
        // TIER 4: Level 25-44 (+ previous tier)
        std::string tier4[] = {"Troll", "Dark Mage", "Vampire", "Werewolf"};
        enemyType = tier4[Utils::getRandomNumber(0, 3)];
    }
    else if (playerLevel < 75)
    {
        // TIER 5: Level 45-74 (+ previous tier)
        std::string tier5[] = {"Vampire", "Werewolf", "Demon", "Lich"};
        enemyType = tier5[Utils::getRandomNumber(0, 3)];
    }
    else
    {
        // TIER 6: Level 75+ (Endgame)
        std::string tier6[] = {"Demon", "Lich", "Dragon", "Elder Dragon"};
        enemyType = tier6[Utils::getRandomNumber(0, 3)];
    }
    
    // Difficulty = player level (cu scaling)
    int difficulty = playerLevel;
    
    return new Enemy(enemyType, difficulty);
}

void GameMenu::startBossBattle()
{
    if (!player)
    {
        std::cout << "No character created!" << std::endl;
        return;
    }
    
    Utils::clearScreen();
    
    // Level requirement pentru boss
    int minLevel = 10;
    if (player->getLevel() < minLevel)
    {
        std::cout << "\n⚠️  BOSS CHALLENGE LOCKED ⚠️" << std::endl;
        std::cout << "You need to be at least Level " << minLevel << " to fight a boss!" << std::endl;
        std::cout << "Your level: " << player->getLevel() << std::endl;
        std::cout << "\n💡 TIP: Train against regular enemies first!" << std::endl;
        Utils::pressEnterToContinue();
        return;
    }
    
    // Alege boss bazat pe level
    std::string bossType;
    int bossLevel = player->getLevel();
    
    if (bossLevel < 20)
        bossType = "Orc Chieftain";
    else if (bossLevel < 35)
        bossType = "Vampire Lord";
    else if (bossLevel < 50)
        bossType = "Demon King";
    else if (bossLevel < 70)
        bossType = "Ancient Lich";
    else
        bossType = "Elder Dragon";
    
    std::cout << "\n╔═══════════════════════════════════════╗" << std::endl;
    std::cout << "║     ⚔️  BOSS CHALLENGE! ⚔️            ║" << std::endl;
    std::cout << "╚═══════════════════════════════════════╝" << std::endl;
    std::cout << "\n⚠️  WARNING: Boss battles are EXTREMELY difficult!" << std::endl;
    std::cout << "• 3x HP" << std::endl;
    std::cout << "• Multiple phases" << std::endl;
    std::cout << "• Increased stats" << std::endl;
    std::cout << "• Massive rewards if you win!\n" << std::endl;
    
    if (!Utils::confirmAction("Challenge the boss?"))
    {
        return;
    }
    
    // Create boss
    Boss* boss = new Boss(bossType, bossLevel);
    
    // Start combat cu boss
    CombatSystem combat(player, boss);
    combat.startBattle();
    
    // Verifică dacă boss-ul a fost învins
    if (boss->getHP() <= 0 && player->getHP() > 0)
    {
        std::cout << "\n🏆 BOSS DEFEATED! 🏆" << std::endl;
        std::cout << "You are truly a champion!" << std::endl;
        
        // Boss achievements
        achievements->incrementProgress("boss_slayer", 1);
        
        if (bossType == "Elder Dragon")
        {
            achievements->unlockAchievement("dragon_hunter");
        }
    }
    
    delete boss;
}

void GameMenu::viewAchievements()
{
    if (!player)
    {
        std::cout << "No character created!" << std::endl;
        return;
    }
    
    achievements->displayAll();
    Utils::pressEnterToContinue();
}

void GameMenu::initMateriaSource()
{
    source = new MateriaSource();
    source->learnMateria(new Ice());
    source->learnMateria(new Fire());
    source->learnMateria(new Lightning());
    source->learnMateria(new Poison());
    source->learnMateria(new Shield());
    source->learnMateria(new Cure());
}

