#ifndef CHARACTER_HPP
#define CHARACTER_HPP

#include "ICharacter.hpp"
#include "AMateria.hpp"
#include <iostream>
#include <iomanip>   // Pentru std::setw în display functions

class Character : public ICharacter
{
protected:
    std::string name;
    AMateria *inventory[4];
    
    // === STATISTICI DE BAZĂ ===
    int maxHP;
    int currentHP;
    int maxMP;
    int currentMP;
    int attack;
    int defense;
    int magicPower;
    int luck;              // Pentru critical hits (NOU!)
    int gold;
    int level;
    int experience;
    
    // === STATUS EFFECTS ===
    bool isPoisoned;
    bool isStunned;
    bool isShielded;
    bool isBurning;
    bool isFrozen;
    int poisonDuration;
    int burnDuration;
    int stunDuration;
    int shieldDuration;
    int freezeDuration;
    
    // === GARBAGE COLLECTION ===
    AMateria** floor;        // Array dinamic pentru materii unequipped
    int floorSize;           // Câte materii sunt pe floor
    int floorCapacity;       // Capacitate maximă alocată

public:
    Character(std::string const &name);
    Character(const Character &other);
    Character &operator=(const Character &other);
    ~Character();

    std::string const &getName() const;
    void equip(AMateria *m);
    void unequip(int idx);
    void use(int idx, ICharacter &target);
    AMateria* getMateriaAt(int idx) const;  // Helper pentru AI să verifice tipul materiei
    AMateria* removeMateria(int idx);       // Remove și returnează materia pentru crafting
    
    // === GESTIONARE HP/MP ===
    int getHP() const;
    int getMaxHP() const;
    int getMP() const;
    int getMaxMP() const;
    void takeDamage(int amount);
    void takeDamage(int amount, bool& wasCritical);  // Overload pentru critical tracking
    void heal(int amount);
    void consumeMP(int amount);
    void restoreMP(int amount);
    bool isAlive() const;
    bool rollCritical() const;  // Roll pentru critical hit
    
    // === GESTIONARE STATISTICI ===
    int getAttack() const;
    int getDefense() const;
    int getMagicPower() const;
    int getLuck() const;
    int getCritChance() const;     // Șansa de critical hit (0-100)
    int getGold() const;
    void addGold(int amount);
    void spendGold(int amount);
    int getLevel() const;
    int getExperience() const;
    int getXPNeeded() const;           // XP necesar pentru next level
    void gainExperience(int amount);
    void levelUp();
    
    // === STATUS EFFECTS ===
    bool hasStatusEffect(std::string const &effect) const;
    void applyStatusEffect(std::string const &effect, int duration);
    void removeStatusEffect(std::string const &effect);
    void updateStatusEffects();      // Apelat la fiecare turn
    void clearAllStatusEffects();    // Clear all la finalul battle
    
    // === AFIȘARE ===
    void displayStats() const;
    void displayHealthBar() const;
    void displayManaBar() const;
    void displayInventory() const;
    void displayStatusEffects() const;
    
    // === GARBAGE COLLECTION ===
    void addToFloor(AMateria* m);
    void cleanFloor();
    AMateria* pickFromFloor(int idx);
    void displayFloor() const;
    int getFloorSize() const;

private:
    // === HELPER METHODS ===
    void initStats();                           // Inițializare stats default
    void initStatusEffects();                   // Inițializare status effects
    void initFloor();                           // Inițializare garbage collector
    int calculateDamageReduction(int damage) const;  // Calculează damage după defense
    void resizeFloor();                         // Mărește capacity-ul floor-ului
};

#endif
