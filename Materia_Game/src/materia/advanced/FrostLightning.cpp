#include "FrostLightning.hpp"
#include "ICharacter.hpp"
#include "Character.hpp"
#include <cstdlib>

FrostLightning::FrostLightning() : AMateria("frostlightning")
{
    // Ice + Lightning = Similar la Blizzard (original recipe era ice+lightning)
    manaCost = 35;
    baseMana = 35;
    power = 50;
    basePower = 50;
    effectType = "debuff";
    effectDuration = 2;
}

FrostLightning::FrostLightning(const FrostLightning &other) : AMateria(other)
{
}

FrostLightning &FrostLightning::operator=(const FrostLightning &other)
{
    if (this != &other)
    {
        AMateria::operator=(other);
    }
    return *this;
}

FrostLightning::~FrostLightning()
{
}

AMateria *FrostLightning::clone() const
{
    return new FrostLightning(*this);
}

void FrostLightning::use(ICharacter &target)
{
    std::cout << "❄️⚡ * STRIKES " << target.getName() << " WITH FROST LIGHTNING * ⚡❄️" << std::endl;
    
    Character* charTarget = dynamic_cast<Character*>(&target);
    if (charTarget)
    {
        int baseDamage = power;
        int variation = (rand() % 7) - 3;
        int finalDamage = baseDamage + variation;
        
        if (finalDamage < 1)
            finalDamage = 1;
        
        charTarget->takeDamage(finalDamage);
        applyEffect(charTarget);
    }
}

int FrostLightning::calculateEffect(Character* user, Character* target) const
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

void FrostLightning::applyEffect(Character* target) const
{
    if (!target)
        return;
    
    // Aplică ambele: freeze + stun
    target->applyStatusEffect("freeze", 1);
    target->applyStatusEffect("stun", 1);
}

std::string FrostLightning::getDescription() const
{
    return "FrostLightning: [CRAFTED] Freezes AND stuns target!";
}

