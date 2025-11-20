#include "Plague.hpp"
#include "ICharacter.hpp"
#include "Character.hpp"
#include <cstdlib>

Plague::Plague() : AMateria("plague")
{
    // Poison + Fire = Burn + Poison combo
    manaCost = 42;
    baseMana = 42;
    power = 48;
    basePower = 48;
    effectType = "debuff";
    effectDuration = 3;
}

Plague::Plague(const Plague &other) : AMateria(other)
{
}

Plague &Plague::operator=(const Plague &other)
{
    if (this != &other)
    {
        AMateria::operator=(other);
    }
    return *this;
}

Plague::~Plague()
{
}

AMateria *Plague::clone() const
{
    return new Plague(*this);
}

void Plague::use(ICharacter &target)
{
    std::cout << "💀 * INFECTS " << target.getName() << " WITH PLAGUE * 💀" << std::endl;
    
    Character* charTarget = dynamic_cast<Character*>(&target);
    if (charTarget)
    {
        int baseDamage = power;
        int variation = (rand() % 8) - 4;
        int finalDamage = baseDamage + variation;
        
        if (finalDamage < 1)
            finalDamage = 1;
        
        charTarget->takeDamage(finalDamage);
        applyEffect(charTarget);
    }
}

int Plague::calculateEffect(Character* user, Character* target) const
{
    (void)target;
    
    if (!user)
        return power;
    
    int damage = power + user->getMagicPower();
    int variation = (rand() % 10) - 5;
    damage += (damage * variation) / 100;
    
    if (damage < 1)
        damage = 1;
    
    return damage;
}

void Plague::applyEffect(Character* target) const
{
    if (!target)
        return;
    
    // Aplică AMBELE efecte: burn + poison!
    target->applyStatusEffect("burn", 2);
    target->applyStatusEffect("poison", 3);
}

std::string Plague::getDescription() const
{
    return "Plague: [CRAFTED] Deadly combo. Burns AND poisons target!";
}

