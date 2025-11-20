#include "Fire.hpp"
#include "ICharacter.hpp"
#include "Character.hpp"
#include <cstdlib>

Fire::Fire() : AMateria("fire")
{
    // Setează values specifice Fire (BALANCED)
    manaCost = 15;      // Era 18, acum 15
    baseMana = 15;
    power = 25;         // Era 30, acum 25
    basePower = 25;
    effectType = "damage";
    effectDuration = 3;  // Burn duration dacă se aplică
}

Fire::Fire(const Fire &other) : AMateria(other)
{
}

Fire &Fire::operator=(const Fire &other)
{
    if (this != &other)
    {
        AMateria::operator=(other);
    }
    return *this;
}

Fire::~Fire()
{
}

AMateria *Fire::clone() const
{
    return new Fire(*this);
}

void Fire::use(ICharacter &target)
{
    std::cout << "🔥 * launches a fireball at " << target.getName() << " *" << std::endl;
    
    // Convertim ICharacter la Character pentru damage
    Character* charTarget = dynamic_cast<Character*>(&target);
    if (charTarget)
    {
        // Calculăm și aplicăm damage
        int baseDamage = power;
        int variation = (rand() % 5) - 2;
        int finalDamage = baseDamage + variation;
        
        if (finalDamage < 1)
            finalDamage = 1;
        
        charTarget->takeDamage(finalDamage);
        
        // Aplicăm burn effect
        applyEffect(charTarget);
    }
}

int Fire::calculateEffect(Character* user, Character* target) const
{
    (void)target;  // Unused pentru damage calculation
    
    if (!user)
        return power;
    
    // Damage = power + (magicPower / 2) - mai puternic decât Ice
    int damage = power + (user->getMagicPower() / 2);
    
    // Variație aleatorie ±10%
    int variation = (rand() % 20) - 10;  // -10 to +10
    damage += (damage * variation) / 100;
    
    if (damage < 1)
        damage = 1;
    
    return damage;
}

void Fire::applyEffect(Character* target) const
{
    if (!target)
        return;
    
    // 50% șansă să aplice burn (damage over time)
    int chance = rand() % 100;
    if (chance < 50)
    {
        target->applyStatusEffect("burn", 3);
    }
}

std::string Fire::getDescription() const
{
    return "Fire: Launches fireball dealing fire damage. 50% chance to burn target for 3 turns.";
}

