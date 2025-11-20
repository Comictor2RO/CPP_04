#ifndef BOSS_HPP
#define BOSS_HPP

#include "Enemy.hpp"

class Boss : public Enemy
{
private:
    int phase;              // Current phase (1, 2, 3)
    int originalMaxHP;      // Pentru phase transitions
    bool phase2Triggered;
    bool phase3Triggered;
    
public:
    Boss(std::string const &type, int difficulty);
    Boss(const Boss &other);
    Boss &operator=(const Boss &other);
    ~Boss();
    
    // Boss-specific methods
    void checkPhaseTransition();
    void announcePhase();
    int getPhase() const;
    bool isBoss() const { return true; }
    
    // Override pentru special behavior
    void initBossStats();
};

#endif


