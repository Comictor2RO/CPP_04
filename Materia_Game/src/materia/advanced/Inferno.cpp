#include "Inferno.hpp"
#include "ICharacter.hpp"
#include "Character.hpp"
#include <cstdlib>

Inferno::Inferno() : AMateria("inferno")
{
    // Fire + Fire = Extreme burn damage
    manaCost = 40;
    baseMana = 40;
    power = 55;
    basePower = 55;
    effectType = "damage";
    effectDuration = 3;  // Burn mai lung
}

Inferno::Inferno(const Inferno &other) : AMateria(other)
{
}

Inferno &Inferno::operator=(const Inferno &other)
{
    if (this != &other)
    {
        AMateria::operator=(other);
    }
    return *this;
}

Inferno::~Inferno()
{
}

AMateria *Inferno::clone() const
{
    return new Inferno(*this);
}

void Inferno::use(ICharacter &target)
{
    std::cout << "🔥 * UNLEASHES AN INFERNO UPON " << target.getName() << " * 🔥" << std::endl;
    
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

int Inferno::calculateEffect(Character* user, Character* target) const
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

void Inferno::applyEffect(Character* target) const
{
    if (!target)
        return;
    
    // 100% șansă să aplice burn pentru 3 turnuri
    target->applyStatusEffect("burn", 3);
}

std::string Inferno::getDescription() const
{
    return "Inferno: [CRAFTED] Extreme fire damage. 100% burn for 3 turns!";
}

