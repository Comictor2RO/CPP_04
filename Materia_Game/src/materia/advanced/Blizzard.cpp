#include "Blizzard.hpp"
#include "ICharacter.hpp"
#include "Character.hpp"
#include <cstdlib>

Blizzard::Blizzard() : AMateria("blizzard")
{
    // Crafted materia - mai puternică
    manaCost = 35;
    baseMana = 35;
    power = 50;  // Mult mai puternic
    basePower = 50;
    effectType = "damage";
    effectDuration = 2;  // Freeze mai lung
}

Blizzard::Blizzard(const Blizzard &other) : AMateria(other)
{
}

Blizzard &Blizzard::operator=(const Blizzard &other)
{
    if (this != &other)
    {
        AMateria::operator=(other);
    }
    return *this;
}

Blizzard::~Blizzard()
{
}

AMateria *Blizzard::clone() const
{
    return new Blizzard(*this);
}

void Blizzard::use(ICharacter &target)
{
    std::cout << "❄️  * SUMMONS A DEVASTATING BLIZZARD UPON " << target.getName() << " * ❄️" << std::endl;
    
    Character* charTarget = dynamic_cast<Character*>(&target);
    if (charTarget)
    {
        // Blizzard e foarte puternic - hybrid de Ice + Lightning
        int baseDamage = power;
        int variation = (rand() % 7) - 3;  // -3 to +3 (mai mare variație)
        int finalDamage = baseDamage + variation;
        
        if (finalDamage < 1)
            finalDamage = 1;
        
        charTarget->takeDamage(finalDamage);
        
        // Aplicăm ambele efecte (freeze + stun chances)
        applyEffect(charTarget);
    }
}

int Blizzard::calculateEffect(Character* user, Character* target) const
{
    (void)target;
    
    if (!user)
        return power;
    
    // Damage foarte mare = power + magicPower
    int damage = power + user->getMagicPower();
    
    // Variație aleatorie ±5%
    int variation = (rand() % 10) - 5;
    damage += (damage * variation) / 100;
    
    if (damage < 1)
        damage = 1;
    
    return damage;
}

void Blizzard::applyEffect(Character* target) const
{
    if (!target)
        return;
    
    // 100% șansă să aplice freeze pentru 2 turnuri (garantat!)
    target->applyStatusEffect("freeze", 2);
}

std::string Blizzard::getDescription() const
{
    return "Blizzard: [CRAFTED] Devastating ice storm. 100% freeze for 2 turns!";
}

