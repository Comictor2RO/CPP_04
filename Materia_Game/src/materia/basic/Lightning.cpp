#include "Lightning.hpp"
#include "ICharacter.hpp"
#include "Character.hpp"
#include <cstdlib>

Lightning::Lightning() : AMateria("lightning")
{
    // Setează values specifice Lightning - cel mai puternic attack (BALANCED)
    manaCost = 20;      // Era 25, acum 20
    baseMana = 20;
    power = 30;         // Era 35, acum 30
    basePower = 30;
    effectType = "damage";
    effectDuration = 1;  // Stun duration dacă se aplică
}

Lightning::Lightning(const Lightning &other) : AMateria(other)
{
}

Lightning &Lightning::operator=(const Lightning &other)
{
    if (this != &other)
    {
        AMateria::operator=(other);
    }
    return *this;
}

Lightning::~Lightning()
{
}

AMateria *Lightning::clone() const
{
    return new Lightning(*this);
}

void Lightning::use(ICharacter &target)
{
    std::cout << "⚡ * strikes " << target.getName() << " with lightning *" << std::endl;
    
    // Convertim ICharacter la Character pentru damage
    Character* charTarget = dynamic_cast<Character*>(&target);
    if (charTarget)
    {
        // Calculăm și aplicăm damage (Lightning e cel mai puternic)
        int baseDamage = power;
        int variation = (rand() % 5) - 2;
        int finalDamage = baseDamage + variation;
        
        if (finalDamage < 1)
            finalDamage = 1;
        
        charTarget->takeDamage(finalDamage);
        
        // Aplicăm stun effect
        applyEffect(charTarget);
    }
}

int Lightning::calculateEffect(Character* user, Character* target) const
{
    (void)target;  // Unused pentru damage calculation
    
    if (!user)
        return power;
    
    // Damage = power + (magicPower / 2) + bonus - cel mai puternic
    int damage = power + (user->getMagicPower() / 2) + 5;
    
    // Variație aleatorie ±10%
    int variation = (rand() % 20) - 10;  // -10 to +10
    damage += (damage * variation) / 100;
    
    if (damage < 1)
        damage = 1;
    
    return damage;
}

void Lightning::applyEffect(Character* target) const
{
    if (!target)
        return;
    
    // 40% șansă să aplice stun pentru 1 turn
    int chance = rand() % 100;
    if (chance < 40)
    {
        target->applyStatusEffect("stun", 1);
    }
}

std::string Lightning::getDescription() const
{
    return "Lightning: Strikes with lightning dealing heavy damage. 40% chance to stun target.";
}

