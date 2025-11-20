#include "ToxicCloud.hpp"
#include "ICharacter.hpp"
#include "Character.hpp"
#include <cstdlib>

ToxicCloud::ToxicCloud() : AMateria("toxiccloud")
{
    // Poison + Poison = Heavy DoT
    manaCost = 35;
    baseMana = 35;
    power = 40;
    basePower = 40;
    effectType = "debuff";
    effectDuration = 5;  // Very long poison
}

ToxicCloud::ToxicCloud(const ToxicCloud &other) : AMateria(other)
{
}

ToxicCloud &ToxicCloud::operator=(const ToxicCloud &other)
{
    if (this != &other)
    {
        AMateria::operator=(other);
    }
    return *this;
}

ToxicCloud::~ToxicCloud()
{
}

AMateria *ToxicCloud::clone() const
{
    return new ToxicCloud(*this);
}

void ToxicCloud::use(ICharacter &target)
{
    std::cout << "☠️  * ENGULFS " << target.getName() << " IN A TOXIC CLOUD * ☠️" << std::endl;
    
    Character* charTarget = dynamic_cast<Character*>(&target);
    if (charTarget)
    {
        int baseDamage = power;
        int variation = (rand() % 6) - 3;
        int finalDamage = baseDamage + variation;
        
        if (finalDamage < 1)
            finalDamage = 1;
        
        charTarget->takeDamage(finalDamage);
        applyEffect(charTarget);
    }
}

int ToxicCloud::calculateEffect(Character* user, Character* target) const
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

void ToxicCloud::applyEffect(Character* target) const
{
    if (!target)
        return;
    
    // 100% poison pentru 5 turnuri - foarte lung!
    target->applyStatusEffect("poison", 5);
}

std::string ToxicCloud::getDescription() const
{
    return "ToxicCloud: [CRAFTED] Deadly poison cloud. 100% poison for 5 turns!";
}

