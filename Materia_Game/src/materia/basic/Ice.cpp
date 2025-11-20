#include "Ice.hpp"
#include "ICharacter.hpp"
#include "Character.hpp"   // ADĂUGAT
#include <cstdlib>          // Pentru rand() în applyEffect
#include <ctime>            // Pentru srand()

Ice::Ice() : AMateria("ice")
{
    // Setează values specifice Ice (BALANCED)
    manaCost = 12;      // Era 15, acum 12 (-20%)
    baseMana = 12;      // Store original for upgrades
    power = 20;         // Era 25, acum 20 (-20%)
    basePower = 20;     // Store original for upgrades
    effectType = "damage";
    effectDuration = 2;  // Freeze duration dacă se aplică
}

Ice::Ice(const Ice &other) : AMateria(other)
{
}

Ice &Ice::operator=(const Ice &other)
{
    if (this != &other)
    {
        AMateria::operator=(other);
    }
    return *this;
}

Ice::~Ice()
{
}

AMateria *Ice::clone() const
{
    return new Ice(*this);
}

void Ice::use(ICharacter &target)
{
    std::cout << "❄️ * shoots an ice bolt at " << target.getName() << " *" << std::endl;
    
    // Convertim ICharacter la Character pentru damage
    Character* charTarget = dynamic_cast<Character*>(&target);
    if (charTarget)
    {
        // Calculăm damage-ul (trebuie să știm cine e user-ul pentru scaling)
        // Pentru simplitate, folosim doar power-ul de bază + variație random
        int baseDamage = power;
        int variation = (rand() % 5) - 2;  // -2 to +2
        int finalDamage = baseDamage + variation;
        
        if (finalDamage < 1)
            finalDamage = 1;
        
        // Aplicăm damage
        charTarget->takeDamage(finalDamage);
        
        // Aplicăm status effect (freeze chance)
        applyEffect(charTarget);
    }
}

int Ice::calculateEffect(Character* user, Character* target) const
{
    (void)target;  // Unused pentru damage calculation
    
    if (!user)
        return power;
    
    // Damage = power + (magicPower / 2)
    int damage = power + (user->getMagicPower() / 2);
    
    // Variație aleatorie ±10%
    int variation = (rand() % 20) - 10;  // -10 to +10
    damage += (damage * variation) / 100;
    
    if (damage < 1)
        damage = 1;
    
    return damage;
}

void Ice::applyEffect(Character* target) const
{
    if (!target)
        return;
    
    // 25% șansă să aplice freeze (BALANCED - era 20%, acum 25%)
    int chance = rand() % 100;
    if (chance < 25)
    {
        target->applyStatusEffect("freeze", 2);
    }
}

std::string Ice::getDescription() const
{
    return "Ice: Shoots ice bolt dealing cold damage. 20% chance to freeze target.";
}
