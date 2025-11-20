#include "AMateria.hpp"
#include "ICharacter.hpp"
#include "Character.hpp"
#include <sstream>  // Pentru std::stringstream în getDescription()

AMateria::AMateria(std::string const &type) : type(type), manaCost(0), baseMana(0), power(0), basePower(0), 
    effectType("none"), effectDuration(0), level(1), maxLevel(5)
{
}

AMateria::AMateria(const AMateria &other) : type(other.type), manaCost(other.manaCost), baseMana(other.baseMana),
    power(other.power), basePower(other.basePower), effectType(other.effectType), effectDuration(other.effectDuration),
    level(other.level), maxLevel(other.maxLevel)
{
}

AMateria &AMateria::operator=(const AMateria &other)
{
    if (this != &other)
    {
        // Don't copy type (as per requirements)
    }
    return *this;
}

AMateria::~AMateria()
{
}

std::string const &AMateria::getType() const
{
    return type;
}

void AMateria::use(ICharacter &target)
{
    (void)target;
}

// === GETTERI ===

int AMateria::getManaCost() const
{
    return manaCost;
}

int AMateria::getPower() const
{
    return power;
}

std::string const &AMateria::getEffectType() const
{
    return effectType;
}

int AMateria::getEffectDuration() const
{
    return effectDuration;
}

// === SETTERI ===

void AMateria::setManaCost(int cost)
{
    if (cost >= 0)
        manaCost = cost;
}

void AMateria::setPower(int pow)
{
    if (pow >= 0)
        power = pow;
}

void AMateria::setEffectDuration(int duration)
{
    if (duration >= 0)
        effectDuration = duration;
}

// === METODE DE COMBAT ===

int AMateria::calculateEffect(Character* user, Character* target) const
{
    // Implementare de bază - clasele derivate o vor suprascrie
    (void)user;    // Evită warning de unused parameter
    (void)target;
    return power;  // Returnează doar power-ul de bază
}

void AMateria::applyEffect(Character* target) const
{
    // Implementare de bază goală - clasele derivate o vor suprascrie
    (void)target;  // Evită warning
    // Status effects vor fi aplicate în Ice, Fire, etc.
}

std::string AMateria::getDescription() const
{
    // Crează o descriere generică
    std::string desc = "Type: " + type;
    desc += " | MP Cost: ";
    
    // Convertește int la string (C++98 compatible)
    std::stringstream ss;
    ss << manaCost;
    desc += ss.str();
    
    desc += " | Power: ";
    ss.str("");  // Clear stringstream
    ss << power;
    desc += ss.str();
    
    desc += " | Effect: " + effectType;
    
    return desc;
}

// Helper pentru AI - verifică dacă materia se folosește pe sine sau pe inamic
bool AMateria::isSelfTarget() const
{
    // Heal și Buff se folosesc pe SINE
    // Damage și Debuff se folosesc pe INAMIC
    return (effectType == "heal" || effectType == "buff");
}

// ===== UPGRADE SYSTEM =====

int AMateria::getLevel() const
{
    return level;
}

int AMateria::getMaxLevel() const
{
    return maxLevel;
}

bool AMateria::canUpgrade() const
{
    return level < maxLevel;
}

int AMateria::getUpgradeCost() const
{
    // Cost doubling: 200, 400, 800, 1600
    int baseCost = 200;
    int multiplier = 1;
    for (int i = 1; i < level; i++)
    {
        multiplier *= 2;
    }
    return baseCost * multiplier;
}

void AMateria::upgrade()
{
    if (!canUpgrade())
        return;
    
    level++;
    
    // Calculate new stats based on level
    // Level 2: -10% MP, +20% power
    // Level 3: -20% MP, +40% power
    // Level 4: -30% MP, +60% power
    // Level 5: -40% MP, +80% power
    
    float manaReduction = (level - 1) * 0.10f;  // 10% per level
    float powerIncrease = (level - 1) * 0.20f;  // 20% per level
    
    manaCost = (int)(baseMana * (1.0f - manaReduction));
    if (manaCost < 5)
        manaCost = 5;  // Minimum 5 MP
    
    power = (int)(basePower * (1.0f + powerIncrease));
}
