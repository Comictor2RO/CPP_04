#include "Shield.hpp"
#include "ICharacter.hpp"
#include "Character.hpp"

Shield::Shield() : AMateria("shield")
{
    // Setează values specifice Shield - protective buff (BALANCED)
    manaCost = 12;      // Era 15, acum 12
    baseMana = 12;
    power = 0;          // Nu afectează calculul damage
    basePower = 0;
    effectType = "buff";
    effectDuration = 3;  // Shield duration
}

Shield::Shield(const Shield &other) : AMateria(other)
{
}

Shield &Shield::operator=(const Shield &other)
{
    if (this != &other)
    {
        AMateria::operator=(other);
    }
    return *this;
}

Shield::~Shield()
{
}

AMateria *Shield::clone() const
{
    return new Shield(*this);
}

void Shield::use(ICharacter &target)
{
    std::cout << "🛡️ * creates a protective barrier around " << target.getName() << " *" << std::endl;
    
    // Convertim ICharacter la Character
    Character* charTarget = dynamic_cast<Character*>(&target);
    if (charTarget)
    {
        // Shield nu face damage, doar aplică protective buff
        applyEffect(charTarget);
    }
}

int Shield::calculateEffect(Character* user, Character* target) const
{
    (void)user;    // Unused - shield nu face damage
    (void)target;  // Unused
    
    // Shield nu face damage, returnează 0
    return 0;
}

void Shield::applyEffect(Character* target) const
{
    if (!target)
        return;
    
    // Aplică shield pentru 3 turnuri (reduce damage-ul cu 50%)
    target->applyStatusEffect("shield", 3);
}

std::string Shield::getDescription() const
{
    return "Shield: Creates protective barrier reducing damage by 50% for 3 turns.";
}

