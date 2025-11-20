#include "ThunderStorm.hpp"
#include "ICharacter.hpp"
#include "Character.hpp"
#include <cstdlib>

ThunderStorm::ThunderStorm() : AMateria("thunderstorm")
{
    // Lightning + Lightning = AoE + guaranteed stun
    manaCost = 45;
    baseMana = 45;
    power = 60;
    basePower = 60;
    effectType = "debuff";
    effectDuration = 2;
}

ThunderStorm::ThunderStorm(const ThunderStorm &other) : AMateria(other)
{
}

ThunderStorm &ThunderStorm::operator=(const ThunderStorm &other)
{
    if (this != &other)
    {
        AMateria::operator=(other);
    }
    return *this;
}

ThunderStorm::~ThunderStorm()
{
}

AMateria *ThunderStorm::clone() const
{
    return new ThunderStorm(*this);
}

void ThunderStorm::use(ICharacter &target)
{
    std::cout << "⚡ * CALLS DOWN A THUNDER STORM ON " << target.getName() << " * ⚡" << std::endl;
    
    Character* charTarget = dynamic_cast<Character*>(&target);
    if (charTarget)
    {
        int baseDamage = power;
        int variation = (rand() % 10) - 5;
        int finalDamage = baseDamage + variation;
        
        if (finalDamage < 1)
            finalDamage = 1;
        
        charTarget->takeDamage(finalDamage);
        applyEffect(charTarget);
    }
}

int ThunderStorm::calculateEffect(Character* user, Character* target) const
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

void ThunderStorm::applyEffect(Character* target) const
{
    if (!target)
        return;
    
    // 100% stun pentru 2 turnuri
    target->applyStatusEffect("stun", 2);
}

std::string ThunderStorm::getDescription() const
{
    return "ThunderStorm: [CRAFTED] Massive lightning. 100% stun for 2 turns!";
}

