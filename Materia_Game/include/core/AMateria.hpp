#ifndef AMATERIA_HPP
#define AMATERIA_HPP

#include <iostream>
#include <string>

class Character;  // Forward declaration pentru metodele noi
class ICharacter;

class AMateria
{
protected:
    std::string type;
    int manaCost;           // Cât MP consumă materia (current, after upgrades)
    int baseMana;           // Original mana cost
    int power;              // Puterea de bază a materiei (current, after upgrades)
    int basePower;          // Original power
    std::string effectType; // "damage", "heal", "buff", "debuff"
    int effectDuration;     // Pentru status effects (în turnuri)
    int level;              // Materia level (1-5)
    int maxLevel;           // Maximum level (5)

public:
    AMateria(std::string const &type);
    AMateria(const AMateria &other);
    AMateria &operator=(const AMateria &other);
    virtual ~AMateria();

    std::string const &getType() const;
    virtual AMateria *clone() const = 0;
    virtual void use(ICharacter &target);

    // Getteri pentru noi membri
    int getManaCost() const;
    int getPower() const;
    std::string const &getEffectType() const;
    int getEffectDuration() const;

    // Setteri (utili pentru upgrade-uri viitoare)
    void setManaCost(int cost);
    void setPower(int pow);
    void setEffectDuration(int duration);
    
    // Upgrade system
    int getLevel() const;
    int getMaxLevel() const;
    bool canUpgrade() const;
    int getUpgradeCost() const;
    void upgrade();  // Upgrade materia to next level

    // Metode virtuale pentru combat system
    virtual int calculateEffect(Character* user, Character* target) const;
    virtual void applyEffect(Character* target) const;
    virtual std::string getDescription() const;
    
    // Helper pentru AI - verifică dacă materia se folosește pe sine (heal/buff) sau pe inamic (damage/debuff)
    bool isSelfTarget() const;
};

#endif