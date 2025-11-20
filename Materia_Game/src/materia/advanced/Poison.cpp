#include "Poison.hpp"
#include "ICharacter.hpp"
#include "Character.hpp"
#include <cstdlib>

Poison::Poison() : AMateria("poison")
{
    // Setează values specifice Poison - damage mic inițial, dar DoT puternic (BALANCED)
    manaCost = 10;      // Era 12, acum 10
    baseMana = 10;
    power = 8;          // Era 10, acum 8
    basePower = 8;
    effectType = "debuff";
    effectDuration = 4;  // Era 5, acum 4 turnuri
}

Poison::Poison(const Poison &other) : AMateria(other)
{
}

Poison &Poison::operator=(const Poison &other)
{
    if (this != &other)
    {
        AMateria::operator=(other);
    }
    return *this;
}

Poison::~Poison()
{
}

AMateria *Poison::clone() const
{
    return new Poison(*this);
}

void Poison::use(ICharacter &target)
{
    std::cout << "☠️ * poisons " << target.getName() << " *" << std::endl;
    
    // Convertim ICharacter la Character pentru damage
    Character* charTarget = dynamic_cast<Character*>(&target);
    if (charTarget)
    {
        // Poison face damage mic direct, dar aplică DoT puternic
        int baseDamage = power;
        int variation = (rand() % 3) - 1;
        int finalDamage = baseDamage + variation;
        
        if (finalDamage < 1)
            finalDamage = 1;
        
        charTarget->takeDamage(finalDamage);
        
        // Aplicăm poison effect (DoT principal)
        applyEffect(charTarget);
    }
}

int Poison::calculateEffect(Character* user, Character* target) const
{
    (void)target;  // Unused pentru damage calculation
    (void)user;    // Poison face damage mic inițial
    
    // Damage inițial mic - adevăratul damage vine din DoT
    int damage = power;
    
    // Variație aleatorie ±5%
    int variation = (rand() % 10) - 5;  // -5 to +5
    damage += (damage * variation) / 100;
    
    if (damage < 1)
        damage = 1;
    
    return damage;
}

void Poison::applyEffect(Character* target) const
{
    if (!target)
        return;
    
    // 85% șansă să aplice poison pentru 4 turnuri (BALANCED - era 80% pentru 5 turn)
    int chance = rand() % 100;
    if (chance < 85)
    {
        target->applyStatusEffect("poison", 4);
    }
}

std::string Poison::getDescription() const
{
    return "Poison: Inflicts poison dealing damage over time. 80% chance to poison for 5 turns.";
}

