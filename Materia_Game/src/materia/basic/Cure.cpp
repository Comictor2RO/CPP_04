#include "Cure.hpp"
#include "ICharacter.hpp"
#include "Character.hpp"   // ADĂUGAT
#include <cstdlib>         // Pentru rand()

Cure::Cure() : AMateria("cure")
{
    // Setează values specifice Cure (BALANCED)
    manaCost = 15;      // Era 20, acum 15
    baseMana = 15;
    power = 35;         // Era 30, acum 35 (healing mai eficient)
    basePower = 35;
    effectType = "heal";
    effectDuration = 0;  // Healing e instant
}

Cure::Cure(const Cure &other) : AMateria(other)
{
}

Cure &Cure::operator=(const Cure &other)
{
    if (this != &other)
    {
        AMateria::operator=(other);
    }
    return *this;
}

Cure::~Cure()
{
}

AMateria *Cure::clone() const
{
    return new Cure(*this);
}

void Cure::use(ICharacter &target)
{
    std::cout << "💚 * heals " << target.getName() << "'s wounds *" << std::endl;
    
    // Convertim ICharacter la Character pentru healing
    Character* charTarget = dynamic_cast<Character*>(&target);
    if (charTarget)
    {
        // Calculăm healing
        int baseHealing = power;
        int variation = (rand() % 5) - 2;
        int finalHealing = baseHealing + variation;
        
        if (finalHealing < 1)
            finalHealing = 1;
        
        // Aplicăm healing
        charTarget->heal(finalHealing);
        
        // Cure nu are status effect, doar vindecă
    }
}

int Cure::calculateEffect(Character* user, Character* target) const
{
    (void)target;  // Unused pentru healing
    
    if (!user)
        return power;
    
    // Healing = power + (magicPower / 2)
    int healing = power + (user->getMagicPower() / 2);
    
    // Variație aleatorie ±5%
    int variation = (rand() % 10) - 5;  // -5 to +5
    healing += (healing * variation) / 100;
    
    if (healing < 1)
        healing = 1;
    
    return healing;
}

void Cure::applyEffect(Character* target) const
{
    if (!target)
        return;
    
    // Calculează healing
    int healing = power;  // Folosește power de bază
    
    // Aplică healing
    target->heal(healing);
}

std::string Cure::getDescription() const
{
    return "Cure: Restores HP to target. More effective with high magic power.";
}
