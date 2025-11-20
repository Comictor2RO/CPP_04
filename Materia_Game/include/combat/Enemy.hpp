#ifndef ENEMY_HPP
#define ENEMY_HPP

#include "Character.hpp"
#include <string>

class Enemy : public Character
{
private:
    int difficultyLevel;  // 1-5
    std::string enemyType;

public:
    Enemy(std::string const &type, int difficulty);
    Enemy(const Enemy &other);
    Enemy &operator=(const Enemy &other);
    ~Enemy();

    void initEnemyStats();
    AMateria* chooseAction();  // AI logic
    int getDifficulty() const;
    std::string const &getEnemyType() const;
};

#endif


