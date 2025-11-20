#include "MagmaBurst.hpp"
#include "ICharacter.hpp"
#include "Character.hpp"
#include <cstdlib>

MagmaBurst::MagmaBurst() : AMateria("magmaburst")
{
    // Fire + Ice = Mixed element damage
    manaCost = 38;
    baseMana = 38;
    power = 52;
    basePower = 52;
    effectType = "damage";
    effectDuration = 2;
}

MagmaBurst::MagmaBurst(const MagmaBurst &other) : AMateria(other)
{
}

MagmaBurst &MagmaBurst::operator=(const MagmaBurst &other)
{
    if (this != &other)
    {
        AMateria::operator=(other);
    }
    return *this;
}

MagmaBurst::~MagmaBurst()
{
}

AMateria *MagmaBurst::clone() const
{
    return new MagmaBurst(*this);
}

void MagmaBurst::use(ICharacter &target)
{
    std::cout << "🌋 * ERUPTS MAGMA AT " << target.getName() << " * 🌋" << std::endl;
    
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

int MagmaBurst::calculateEffect(Character* user, Character* target) const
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

void MagmaBurst::applyEffect(Character* target) const
{
    if (!target)
        return;
    
    // 50% șansă burn sau freeze
    int chance = rand() % 100;
    if (chance < 50)
        target->applyStatusEffect("burn", 2);
    else
        target->applyStatusEffect("freeze", 1);
}

std::string MagmaBurst::getDescription() const
{
    return "MagmaBurst: [CRAFTED] Mixed element attack. Burn or Freeze!";
}

