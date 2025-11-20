#ifndef ACHIEVEMENT_HPP
#define ACHIEVEMENT_HPP

#include <string>

struct Achievement
{
    std::string id;
    std::string name;
    std::string description;
    bool unlocked;
    int progress;
    int requirement;
};

class AchievementManager
{
private:
    Achievement* achievements;
    int achievementCount;
    int totalUnlocked;
    
public:
    AchievementManager();
    ~AchievementManager();
    
    // Core methods
    void checkAchievement(std::string id, int currentValue);
    void unlockAchievement(std::string id);
    bool isUnlocked(std::string id) const;
    
    // Display methods
    void displayAll() const;
    void displayRecent() const;
    void displayStats() const;
    
    // Progress tracking
    void incrementProgress(std::string id, int amount = 1);
    int getProgress(std::string id) const;
    int getTotalUnlocked() const { return totalUnlocked; }
    
private:
    int findAchievementIndex(std::string id) const;
    void initAchievements();
    void displayAchievement(const Achievement &ach) const;
};

#endif

