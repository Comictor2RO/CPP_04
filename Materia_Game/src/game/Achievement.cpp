#include "Achievement.hpp"
#include "Utils.hpp"
#include <iostream>
#include <iomanip>

AchievementManager::AchievementManager() : totalUnlocked(0)
{
    initAchievements();
}

AchievementManager::~AchievementManager()
{
    delete[] achievements;
}

void AchievementManager::initAchievements()
{
    achievementCount = 20;
    achievements = new Achievement[achievementCount];
    
    // Combat achievements (C++98 compatible)
    achievements[0].id = "first_blood";
    achievements[0].name = "First Blood";
    achievements[0].description = "Win your first battle";
    achievements[0].unlocked = false;
    achievements[0].progress = 0;
    achievements[0].requirement = 1;
    
    achievements[1].id = "warrior";
    achievements[1].name = "Warrior";
    achievements[1].description = "Win 10 battles";
    achievements[1].unlocked = false;
    achievements[1].progress = 0;
    achievements[1].requirement = 10;
    
    achievements[2].id = "veteran";
    achievements[2].name = "Veteran";
    achievements[2].description = "Win 50 battles";
    achievements[2].unlocked = false;
    achievements[2].progress = 0;
    achievements[2].requirement = 50;
    
    achievements[3].id = "legend";
    achievements[3].name = "Legend";
    achievements[3].description = "Win 100 battles";
    achievements[3].unlocked = false;
    achievements[3].progress = 0;
    achievements[3].requirement = 100;
    
    // Boss achievements
    achievements[4].id = "boss_slayer";
    achievements[4].name = "Boss Slayer";
    achievements[4].description = "Defeat your first boss";
    achievements[4].unlocked = false;
    achievements[4].progress = 0;
    achievements[4].requirement = 1;
    
    achievements[5].id = "dragon_hunter";
    achievements[5].name = "Dragon Hunter";
    achievements[5].description = "Defeat Elder Dragon";
    achievements[5].unlocked = false;
    achievements[5].progress = 0;
    achievements[5].requirement = 1;
    
    // Level achievements
    achievements[6].id = "novice";
    achievements[6].name = "Novice";
    achievements[6].description = "Reach Level 10";
    achievements[6].unlocked = false;
    achievements[6].progress = 0;
    achievements[6].requirement = 10;
    
    achievements[7].id = "expert";
    achievements[7].name = "Expert";
    achievements[7].description = "Reach Level 25";
    achievements[7].unlocked = false;
    achievements[7].progress = 0;
    achievements[7].requirement = 25;
    
    achievements[8].id = "master";
    achievements[8].name = "Master";
    achievements[8].description = "Reach Level 50";
    achievements[8].unlocked = false;
    achievements[8].progress = 0;
    achievements[8].requirement = 50;
    
    achievements[9].id = "grandmaster";
    achievements[9].name = "Grandmaster";
    achievements[9].description = "Reach Level 75";
    achievements[9].unlocked = false;
    achievements[9].progress = 0;
    achievements[9].requirement = 75;
    
    // Crafting achievements
    achievements[10].id = "alchemist";
    achievements[10].name = "Alchemist";
    achievements[10].description = "Craft your first materia";
    achievements[10].unlocked = false;
    achievements[10].progress = 0;
    achievements[10].requirement = 1;
    
    achievements[11].id = "master_crafter";
    achievements[11].name = "Master Crafter";
    achievements[11].description = "Craft 10 materia";
    achievements[11].unlocked = false;
    achievements[11].progress = 0;
    achievements[11].requirement = 10;
    
    // Collection achievements
    achievements[12].id = "collector";
    achievements[12].name = "Collector";
    achievements[12].description = "Own all base materia";
    achievements[12].unlocked = false;
    achievements[12].progress = 0;
    achievements[12].requirement = 6;
    
    achievements[13].id = "completionist";
    achievements[13].name = "Completionist";
    achievements[13].description = "Craft all advanced materia";
    achievements[13].unlocked = false;
    achievements[13].progress = 0;
    achievements[13].requirement = 8;
    
    // Gold achievements
    achievements[14].id = "rich";
    achievements[14].name = "Rich";
    achievements[14].description = "Accumulate 1000 gold";
    achievements[14].unlocked = false;
    achievements[14].progress = 0;
    achievements[14].requirement = 1000;
    
    achievements[15].id = "millionaire";
    achievements[15].name = "Millionaire";
    achievements[15].description = "Accumulate 5000 gold";
    achievements[15].unlocked = false;
    achievements[15].progress = 0;
    achievements[15].requirement = 5000;
    
    // Combat skill achievements
    achievements[16].id = "critical_master";
    achievements[16].name = "Critical Master";
    achievements[16].description = "Land 50 critical hits";
    achievements[16].unlocked = false;
    achievements[16].progress = 0;
    achievements[16].requirement = 50;
    
    achievements[17].id = "untouchable";
    achievements[17].name = "Untouchable";
    achievements[17].description = "Win without taking damage";
    achievements[17].unlocked = false;
    achievements[17].progress = 0;
    achievements[17].requirement = 1;
    
    // Difficulty achievements
    achievements[18].id = "survivor";
    achievements[18].name = "Survivor";
    achievements[18].description = "Complete 10 battles on HARD";
    achievements[18].unlocked = false;
    achievements[18].progress = 0;
    achievements[18].requirement = 10;
    
    achievements[19].id = "true_champion";
    achievements[19].name = "True Champion";
    achievements[19].description = "Defeat Elder Dragon on HARD";
    achievements[19].unlocked = false;
    achievements[19].progress = 0;
    achievements[19].requirement = 1;
}

int AchievementManager::findAchievementIndex(std::string id) const
{
    for (int i = 0; i < achievementCount; i++)
    {
        if (achievements[i].id == id)
            return i;
    }
    return -1;
}

void AchievementManager::checkAchievement(std::string id, int currentValue)
{
    int idx = findAchievementIndex(id);
    if (idx == -1) return;
    
    if (!achievements[idx].unlocked && currentValue >= achievements[idx].requirement)
    {
        unlockAchievement(id);
    }
    else
    {
        achievements[idx].progress = currentValue;
    }
}

void AchievementManager::unlockAchievement(std::string id)
{
    int idx = findAchievementIndex(id);
    if (idx == -1 || achievements[idx].unlocked) return;
    
    achievements[idx].unlocked = true;
    achievements[idx].progress = achievements[idx].requirement;
    totalUnlocked++;
    
    // Display unlock notification
    std::cout << "\n╔═══════════════════════════════════════╗" << std::endl;
    std::cout << "║    🏆 ACHIEVEMENT UNLOCKED! 🏆        ║" << std::endl;
    std::cout << "╠═══════════════════════════════════════╣" << std::endl;
    std::cout << "║ " << std::left << std::setw(37) << achievements[idx].name << " ║" << std::endl;
    std::cout << "║ " << std::left << std::setw(37) << achievements[idx].description << " ║" << std::endl;
    std::cout << "╚═══════════════════════════════════════╝\n" << std::endl;
}

bool AchievementManager::isUnlocked(std::string id) const
{
    int idx = findAchievementIndex(id);
    if (idx == -1) return false;
    return achievements[idx].unlocked;
}

void AchievementManager::incrementProgress(std::string id, int amount)
{
    int idx = findAchievementIndex(id);
    if (idx == -1 || achievements[idx].unlocked) return;
    
    achievements[idx].progress += amount;
    
    if (achievements[idx].progress >= achievements[idx].requirement)
    {
        unlockAchievement(id);
    }
}

int AchievementManager::getProgress(std::string id) const
{
    int idx = findAchievementIndex(id);
    if (idx == -1) return 0;
    return achievements[idx].progress;
}

void AchievementManager::displayAll() const
{
    Utils::clearScreen();
    Utils::displayHeader("ACHIEVEMENTS");
    
    std::cout << "Unlocked: " << totalUnlocked << "/" << achievementCount << std::endl;
    std::cout << "Progress: " << (totalUnlocked * 100 / achievementCount) << "%" << std::endl;
    std::cout << "\n";
    
    // Grupează pe categorii
    std::cout << "=== COMBAT ===" << std::endl;
    for (int i = 0; i <= 3; i++)
        displayAchievement(achievements[i]);
    
    std::cout << "\n=== BOSS BATTLES ===" << std::endl;
    for (int i = 4; i <= 5; i++)
        displayAchievement(achievements[i]);
    
    std::cout << "\n=== PROGRESSION ===" << std::endl;
    for (int i = 6; i <= 9; i++)
        displayAchievement(achievements[i]);
    
    std::cout << "\n=== CRAFTING ===" << std::endl;
    for (int i = 10; i <= 13; i++)
        displayAchievement(achievements[i]);
    
    std::cout << "\n=== WEALTH ===" << std::endl;
    for (int i = 14; i <= 15; i++)
        displayAchievement(achievements[i]);
    
    std::cout << "\n=== SKILL ===" << std::endl;
    for (int i = 16; i <= 17; i++)
        displayAchievement(achievements[i]);
    
    std::cout << "\n=== DIFFICULTY ===" << std::endl;
    for (int i = 18; i <= 19; i++)
        displayAchievement(achievements[i]);
}

void AchievementManager::displayAchievement(const Achievement &ach) const
{
    if (ach.unlocked)
    {
        std::cout << "✅ " << ach.name << " - " << ach.description << std::endl;
    }
    else
    {
        std::cout << "⬜ " << ach.name << " (" << ach.progress << "/" << ach.requirement << ")" << std::endl;
        std::cout << "   " << ach.description << std::endl;
    }
}

void AchievementManager::displayStats() const
{
    std::cout << "\n📊 Achievement Stats:" << std::endl;
    std::cout << "Unlocked: " << totalUnlocked << "/" << achievementCount 
              << " (" << (totalUnlocked * 100 / achievementCount) << "%)" << std::endl;
}

void AchievementManager::displayRecent() const
{
    // Doar cele unlocked recent (ultimele 3)
    int shown = 0;
    for (int i = achievementCount - 1; i >= 0 && shown < 3; i--)
    {
        if (achievements[i].unlocked)
        {
            std::cout << "🏆 " << achievements[i].name << std::endl;
            shown++;
        }
    }
}

