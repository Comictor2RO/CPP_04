#include "HolyLight.hpp"
#include "ICharacter.hpp"
#include "Character.hpp"
#include <cstdlib>

HolyLight::HolyLight() : AMateria("holylight")
{
    // Cure + Cure = Mega Heal
    manaCost = 30;
    baseMana = 30;
    power = 70;  // Massive healing
    basePower = 70;
    effectType = "heal";
    effectDuration = 0;
}

HolyLight::HolyLight(const HolyLight &other) : AMateria(other)
{
}

HolyLight &HolyLight::operator=(const HolyLight &other)
{
    if (this != &other)
    {
        AMateria::operator=(other);
    }
    return *this;
}

HolyLight::~HolyLight()
{
}

AMateria *HolyLight::clone() const
{
    return new HolyLight(*this);
}

void HolyLight::use(ICharacter &target)
{
    std::cout << "✨ * BATHES " << target.getName() << " IN HOLY LIGHT * ✨" << std::endl;
    
    Character* charTarget = dynamic_cast<Character*>(&target);
    if (charTarget)
    {
        int baseHeal = power;
        int variation = (rand() % 10);  // 0-9 bonus
        int finalHeal = baseHeal + variation;
        
        if (finalHeal < 1)
            finalHeal = 1;
        
        charTarget->heal(finalHeal);
        std::cout << "💚 Restored " << finalHeal << " HP!" << std::endl;
    }
}

int HolyLight::calculateEffect(Character* user, Character* target) const
{
    (void)target;
    
    if (!user)
        return power;
    
    // Healing boosted by magic power
    int heal = power + (user->getMagicPower() / 2);
    
    if (heal < 1)
        heal = 1;
    
    return heal;
}

void HolyLight::applyEffect(Character* target) const
{
    (void)target;
    // No status effect for healing
}

std::string HolyLight::getDescription() const
{
    return "HolyLight: [CRAFTED] Massive healing spell. Restores 70+ HP!";
}

