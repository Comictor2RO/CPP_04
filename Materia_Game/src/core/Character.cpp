#include "Character.hpp"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cstdlib>

Character::Character(std::string const &name) : name(name)
{
    for (int i = 0; i < 4; ++i)
        inventory[i] = 0;
    
    // Inițializează noi membri
    initStats();
    initStatusEffects();
    initFloor();
}

Character::Character(const Character &other) : name(other.name)
{
    // Copy inventory
    for (int i = 0; i < 4; ++i)
    {
        if (other.inventory[i])
            inventory[i] = other.inventory[i]->clone();
        else
            inventory[i] = 0;
    }
    
    // Copy toate stats
    maxHP = other.maxHP;
    currentHP = other.currentHP;
    maxMP = other.maxMP;
    currentMP = other.currentMP;
    attack = other.attack;
    defense = other.defense;
    magicPower = other.magicPower;
    gold = other.gold;
    level = other.level;
    experience = other.experience;
    
    // Copy status effects
    isPoisoned = other.isPoisoned;
    isStunned = other.isStunned;
    isShielded = other.isShielded;
    isBurning = other.isBurning;
    isFrozen = other.isFrozen;
    poisonDuration = other.poisonDuration;
    burnDuration = other.burnDuration;
    stunDuration = other.stunDuration;
    shieldDuration = other.shieldDuration;
    freezeDuration = other.freezeDuration;
    
    // Copy floor (deep copy)
    floorCapacity = other.floorCapacity;
    floorSize = other.floorSize;
    floor = new AMateria*[floorCapacity];
    for (int i = 0; i < floorSize; ++i)
    {
        if (other.floor[i])
            floor[i] = other.floor[i]->clone();
        else
            floor[i] = 0;
    }
}

Character &Character::operator=(const Character &other)
{
    if (this != &other)
    {
        // Șterge inventory vechi
        for (int i = 0; i < 4; ++i)
        {
            if (inventory[i])
            {
                delete inventory[i];
                inventory[i] = 0;
            }
        }
        
        // Șterge floor vechi
        cleanFloor();
        delete[] floor;
        
        // Copy name
        name = other.name;
        
        // Deep copy inventory
        for (int i = 0; i < 4; ++i)
        {
            if (other.inventory[i])
                inventory[i] = other.inventory[i]->clone();
            else
                inventory[i] = 0;
        }
        
        // Copy stats
        maxHP = other.maxHP;
        currentHP = other.currentHP;
        maxMP = other.maxMP;
        currentMP = other.currentMP;
        attack = other.attack;
        defense = other.defense;
        magicPower = other.magicPower;
        gold = other.gold;
        level = other.level;
        experience = other.experience;
        
        // Copy status effects
        isPoisoned = other.isPoisoned;
        isStunned = other.isStunned;
        isShielded = other.isShielded;
        isBurning = other.isBurning;
        isFrozen = other.isFrozen;
        poisonDuration = other.poisonDuration;
        burnDuration = other.burnDuration;
        stunDuration = other.stunDuration;
        shieldDuration = other.shieldDuration;
        freezeDuration = other.freezeDuration;
        
        // Deep copy floor
        floorCapacity = other.floorCapacity;
        floorSize = other.floorSize;
        floor = new AMateria*[floorCapacity];
        for (int i = 0; i < floorSize; ++i)
        {
            if (other.floor[i])
                floor[i] = other.floor[i]->clone();
            else
                floor[i] = 0;
        }
    }
    return *this;
}

Character::~Character()
{
    // Șterge inventory
    for (int i = 0; i < 4; ++i)
    {
        if (inventory[i])
            delete inventory[i];
    }
    
    // Șterge floor
    cleanFloor();  // Șterge toate materiile de pe floor
    delete[] floor;  // Șterge array-ul în sine
}

// ============================================
// === HELPER METHODS (PRIVATE) ===
// ============================================

void Character::initStats()
{
    // Stats de bază - valori default pentru un personaj level 1 (BALANCED)
    maxHP = 120;        // +20 pentru mai multă survivabilitate
    currentHP = 120;
    maxMP = 60;         // +10 pentru mai multe spell-uri
    currentMP = 60;
    attack = 10;        // Neschimbat
    defense = 6;        // +1 pentru mai puțină fragilitate
    magicPower = 10;    // +2 pentru scaling mai bun (era 15, coborat la 10)
    luck = 10;          // LUCK stat pentru critical hits! (NOU)
    gold = 150;         // +50 pentru mai multă flexibilitate inițială
    level = 1;
    experience = 0;
}

void Character::initStatusEffects()
{
    // Toate status effects sunt false la început
    isPoisoned = false;
    isStunned = false;
    isShielded = false;
    isBurning = false;
    isFrozen = false;
    poisonDuration = 0;
    burnDuration = 0;
    stunDuration = 0;
    shieldDuration = 0;
    freezeDuration = 0;
}

void Character::initFloor()
{
    // Inițializează garbage collector cu capacitate de 10
    floorCapacity = 10;
    floorSize = 0;
    floor = new AMateria*[floorCapacity];
    for (int i = 0; i < floorCapacity; ++i)
        floor[i] = 0;
}

int Character::calculateDamageReduction(int damage) const
{
    // Formula: damage final = damage - (defense / 2)
    // Dacă are shield activ, reduce damage-ul cu 50%
    int finalDamage = damage - (defense / 2);
    
    if (isShielded)
        finalDamage = finalDamage / 2;
    
    // Damage-ul minim e 1 (nu poate fi negativ sau 0)
    if (finalDamage < 1)
        finalDamage = 1;
    
    return finalDamage;
}

void Character::resizeFloor()
{
    // Dublează capacitatea floor-ului când e plin
    int newCapacity = floorCapacity * 2;
    AMateria** newFloor = new AMateria*[newCapacity];
    
    // Copiază materiile existente
    for (int i = 0; i < floorSize; ++i)
        newFloor[i] = floor[i];
    
    // Inițializează restul cu NULL
    for (int i = floorSize; i < newCapacity; ++i)
        newFloor[i] = 0;
    
    // Șterge vechiul array (NU șterge materiile în sine!)
    delete[] floor;
    
    // Update pointer și capacitate
    floor = newFloor;
    floorCapacity = newCapacity;
}

std::string const &Character::getName() const
{
    return name;
}

// ============================================
// === GESTIONARE HP/MP ===
// ============================================

int Character::getHP() const
{
    return currentHP;
}

int Character::getMaxHP() const
{
    return maxHP;
}

int Character::getMP() const
{
    return currentMP;
}

int Character::getMaxMP() const
{
    return maxMP;
}

void Character::takeDamage(int amount)
{
    if (amount <= 0)
        return;
    
    // Calculează damage după defense și shield
    int finalDamage = calculateDamageReduction(amount);
    
    currentHP -= finalDamage;
    
    // HP nu poate fi negativ
    if (currentHP < 0)
        currentHP = 0;
    
    std::cout << name << " takes " << finalDamage << " damage! ";
    std::cout << "(" << currentHP << "/" << maxHP << " HP)" << std::endl;
}

void Character::takeDamage(int amount, bool& wasCritical)
{
    if (amount <= 0)
        return;
    
    // Calculează damage după defense și shield
    int finalDamage = calculateDamageReduction(amount);
    
    currentHP -= finalDamage;
    
    // HP nu poate fi negativ
    if (currentHP < 0)
        currentHP = 0;
    
    if (wasCritical)
    {
        std::cout << "💥 CRITICAL HIT! 💥 ";
    }
    std::cout << name << " takes " << finalDamage << " damage! ";
    std::cout << "(" << currentHP << "/" << maxHP << " HP)" << std::endl;
}

bool Character::rollCritical() const
{
    int roll = rand() % 100;
    return roll < getCritChance();
}

void Character::heal(int amount)
{
    if (amount <= 0)
        return;
    
    currentHP += amount;
    
    // HP nu poate depăși maxHP
    if (currentHP > maxHP)
        currentHP = maxHP;
    
    std::cout << name << " recovers " << amount << " HP! ";
    std::cout << "(" << currentHP << "/" << maxHP << " HP)" << std::endl;
}

void Character::consumeMP(int amount)
{
    if (amount <= 0)
        return;
    
    currentMP -= amount;
    
    // MP nu poate fi negativ
    if (currentMP < 0)
        currentMP = 0;
}

void Character::restoreMP(int amount)
{
    if (amount <= 0)
        return;
    
    currentMP += amount;
    
    // MP nu poate depăși maxMP
    if (currentMP > maxMP)
        currentMP = maxMP;
}

bool Character::isAlive() const
{
    return currentHP > 0;
}

// ============================================
// === GESTIONARE STATISTICI ===
// ============================================

int Character::getAttack() const
{
    return attack;
}

int Character::getDefense() const
{
    return defense;
}

int Character::getMagicPower() const
{
    return magicPower;
}

int Character::getLuck() const
{
    return luck;
}

int Character::getCritChance() const
{
    // Șansa de critical = luck stat
    // 10 luck = 10% crit chance
    // 50 luck = 50% crit chance
    // Cap la 75% pentru balance
    int chance = luck;
    if (chance > 75)
        chance = 75;
    return chance;
}

int Character::getGold() const
{
    return gold;
}

void Character::addGold(int amount)
{
    if (amount > 0)
        gold += amount;
}

void Character::spendGold(int amount)
{
    if (amount > 0 && gold >= amount)
        gold -= amount;
}

int Character::getLevel() const
{
    return level;
}

int Character::getExperience() const
{
    return experience;
}

int Character::getXPNeeded() const
{
    // Formula de scaling: Base + (Level * Multiplier)
    // Level 1: 100 XP
    // Level 2: 150 XP
    // Level 3: 200 XP
    // Level 5: 300 XP
    // Level 10: 550 XP
    // Scaling progresiv dar nu prea steep
    return 100 + (level * 50);
}

void Character::gainExperience(int amount)
{
    if (amount <= 0)
        return;
    
    experience += amount;
    std::cout << name << " gained " << amount << " XP!" << std::endl;
    
    // Check pentru level up cu XP scaling
    int xpNeeded = getXPNeeded();
    while (experience >= xpNeeded)
    {
        levelUp();
        xpNeeded = getXPNeeded();
    }
}

void Character::levelUp()
{
    level++;
    experience = 0;  // Reset XP după level up
    
    // Crește stats (BALANCED - gains crescute pentru progresie mai satisfăcătoare)
    maxHP += 15;        // Era +20, acum +15
    currentHP = maxHP;  // Full heal la level up
    maxMP += 10;        // Neschimbat
    currentMP = maxMP;  // Full MP la level up
    attack += 3;        // Era +2, acum +3
    defense += 2;       // Era +1, acum +2
    magicPower += 2;    // Era +3, acum +2
    luck += 1;          // +1 luck per level (slowly increase crit chance)
    
    std::cout << "╔═══════════════════════════════╗" << std::endl;
    std::cout << "║       LEVEL UP!               ║" << std::endl;
    std::cout << "║  " << name << " reached level " << level << "!  ║" << std::endl;
    std::cout << "╚═══════════════════════════════╝" << std::endl;
    std::cout << "Stats increased!" << std::endl;
}

// ============================================
// === STATUS EFFECTS ===
// ============================================

bool Character::hasStatusEffect(std::string const &effect) const
{
    if (effect == "poison" || effect == "poisoned")
        return isPoisoned;
    else if (effect == "stun" || effect == "stunned")
        return isStunned;
    else if (effect == "shield" || effect == "shielded")
        return isShielded;
    else if (effect == "burn" || effect == "burning")
        return isBurning;
    else if (effect == "freeze" || effect == "frozen")
        return isFrozen;
    
    return false;
}

void Character::applyStatusEffect(std::string const &effect, int duration)
{
    if (duration <= 0)
        return;
    
    if (effect == "poison")
    {
        isPoisoned = true;
        poisonDuration = duration;
        std::cout << name << " is POISONED for " << duration << " turns!" << std::endl;
    }
    else if (effect == "stun")
    {
        isStunned = true;
        stunDuration = duration;
        std::cout << name << " is STUNNED for " << duration << " turns!" << std::endl;
    }
    else if (effect == "shield")
    {
        isShielded = true;
        shieldDuration = duration;
        std::cout << name << " is SHIELDED for " << duration << " turns!" << std::endl;
    }
    else if (effect == "burn")
    {
        isBurning = true;
        burnDuration = duration;
        std::cout << name << " is BURNING for " << duration << " turns!" << std::endl;
    }
    else if (effect == "freeze")
    {
        isFrozen = true;
        freezeDuration = duration;
        std::cout << name << " is FROZEN for " << duration << " turns!" << std::endl;
    }
}

void Character::removeStatusEffect(std::string const &effect)
{
    if (effect == "poison")
    {
        isPoisoned = false;
        poisonDuration = 0;
    }
    else if (effect == "stun")
    {
        isStunned = false;
        stunDuration = 0;
    }
    else if (effect == "shield")
    {
        isShielded = false;
        shieldDuration = 0;
    }
    else if (effect == "burn")
    {
        isBurning = false;
        burnDuration = 0;
    }
    else if (effect == "freeze")
    {
        isFrozen = false;
        freezeDuration = 0;
    }
}

void Character::updateStatusEffects()
{
    // Aplică damage de la poison
    if (isPoisoned && poisonDuration > 0)
    {
        int poisonDamage = 8;
        currentHP -= poisonDamage;
        if (currentHP < 0)
            currentHP = 0;
        
        std::cout << "🤢 " << name << " takes " << poisonDamage << " poison damage! ";
        std::cout << "(" << currentHP << "/" << maxHP << " HP)" << std::endl;
        
        poisonDuration--;
        if (poisonDuration == 0)
        {
            isPoisoned = false;
            std::cout << "✅ " << name << " is no longer poisoned." << std::endl;
        }
    }
    
    // Aplică damage de la burn
    if (isBurning && burnDuration > 0)
    {
        int burnDamage = 5;
        currentHP -= burnDamage;
        if (currentHP < 0)
            currentHP = 0;
        
        std::cout << "🔥 " << name << " takes " << burnDamage << " burn damage! ";
        std::cout << "(" << currentHP << "/" << maxHP << " HP)" << std::endl;
        
        burnDuration--;
        if (burnDuration == 0)
        {
            isBurning = false;
            std::cout << "✅ " << name << " is no longer burning." << std::endl;
        }
    }
    
    // Update stun duration
    if (isStunned && stunDuration > 0)
    {
        stunDuration--;
        if (stunDuration == 0)
        {
            isStunned = false;
            std::cout << name << " is no longer stunned." << std::endl;
        }
    }
    
    // Update shield duration
    if (isShielded && shieldDuration > 0)
    {
        shieldDuration--;
        if (shieldDuration == 0)
        {
            isShielded = false;
            std::cout << name << "'s shield fades away." << std::endl;
        }
    }
    
    // Update freeze duration
    if (isFrozen && freezeDuration > 0)
    {
        freezeDuration--;
        if (freezeDuration == 0)
        {
            isFrozen = false;
            std::cout << name << " is no longer frozen." << std::endl;
        }
    }
}

void Character::clearAllStatusEffects()
{
    isPoisoned = false;
    isStunned = false;
    isShielded = false;
    isBurning = false;
    isFrozen = false;
    poisonDuration = 0;
    burnDuration = 0;
    stunDuration = 0;
    shieldDuration = 0;
    freezeDuration = 0;
}

// ============================================
// === METODE DE AFIȘARE ===
// ============================================

void Character::displayStats() const
{
    std::cout << "\n╔═══════════════════════════════════╗" << std::endl;
    std::cout << "║  📊 CHARACTER STATS               ║" << std::endl;
    std::cout << "╠═══════════════════════════════════╣" << std::endl;
    std::cout << "║ 👤 Name:     " << std::setw(20) << std::left << name << "║" << std::endl;
    std::cout << "║ ⭐ Level:    " << std::setw(20) << std::left << level << "║" << std::endl;
    
    // Afișează XP ca "current/needed"
    std::stringstream xpDisplay;
    xpDisplay << experience << "/" << getXPNeeded();
    std::cout << "║ 📈 Experience: " << std::setw(18) << std::left << xpDisplay.str() << "║" << std::endl;
    
    std::cout << "║ 💰 Gold:     " << std::setw(20) << std::left << gold << "║" << std::endl;
    std::cout << "╠═══════════════════════════════════╣" << std::endl;
    std::cout << "║ ❤️  HP:      " << currentHP << "/" << maxHP << std::endl;
    std::cout << "║ 💙 MP:       " << currentMP << "/" << maxMP << std::endl;
    std::cout << "║ ⚔️  Attack:  " << std::setw(20) << std::left << attack << "║" << std::endl;
    std::cout << "║ 🛡️  Defense: " << std::setw(20) << std::left << defense << "║" << std::endl;
    std::cout << "║ ✨ Magic:    " << std::setw(20) << std::left << magicPower << "║" << std::endl;
    
    // Afișează Luck și Crit Chance
    std::stringstream luckDisplay;
    luckDisplay << luck << " (" << getCritChance() << "% crit)";
    std::cout << "║ 🍀 Luck:     " << std::setw(20) << std::left << luckDisplay.str() << "║" << std::endl;
    
    std::cout << "╚═══════════════════════════════════╝" << std::endl;
}

void Character::displayHealthBar() const
{
    int barWidth = 20;
    float hpPercent = (float)currentHP / (float)maxHP;
    int filledBars = (int)(hpPercent * barWidth);
    
    std::cout << "❤️  HP: [";
    for (int i = 0; i < barWidth; ++i)
    {
        if (i < filledBars)
            std::cout << "█";
        else
            std::cout << "░";
    }
    std::cout << "] " << currentHP << "/" << maxHP << std::endl;
}

void Character::displayManaBar() const
{
    int barWidth = 20;
    float mpPercent = (float)currentMP / (float)maxMP;
    int filledBars = (int)(mpPercent * barWidth);
    
    std::cout << "💙 MP: [";
    for (int i = 0; i < barWidth; ++i)
    {
        if (i < filledBars)
            std::cout << "█";
        else
            std::cout << "░";
    }
    std::cout << "] " << currentMP << "/" << maxMP << std::endl;
}

void Character::displayInventory() const
{
    std::cout << "\n📦 === INVENTORY ===" << std::endl;
    for (int i = 0; i < 4; ++i)
    {
        std::cout << "[" << (i + 1) << "] ";  // Display 1-4 instead of 0-3
        if (inventory[i])
        {
            // Emoji pentru fiecare tip de materia
            std::string type = inventory[i]->getType();
            if (type == "ice" || type == "blizzard" || type == "frostlightning")
                std::cout << "❄️ ";
            else if (type == "fire" || type == "inferno" || type == "magmaburst")
                std::cout << "🔥 ";
            else if (type == "lightning" || type == "thunderstorm")
                std::cout << "⚡ ";
            else if (type == "poison" || type == "toxiccloud" || type == "plague")
                std::cout << "☠️ ";
            else if (type == "cure" || type == "holylight")
                std::cout << "💚 ";
            else if (type == "shield")
                std::cout << "🛡️ ";
            else
                std::cout << "✨ ";
            
            std::cout << type;
            
            // Display level if upgraded
            if (inventory[i]->getLevel() > 1)
            {
                std::cout << " ⭐Lv" << inventory[i]->getLevel();
            }
            
            std::cout << " (💙" << inventory[i]->getManaCost();
            std::cout << ", ⚔️" << inventory[i]->getPower() << ")";
        }
        else
        {
            std::cout << "⬜ Empty";
        }
        std::cout << std::endl;
    }
}

void Character::displayStatusEffects() const
{
    bool hasAnyEffect = isPoisoned || isStunned || isShielded || isBurning || isFrozen;
    
    if (!hasAnyEffect)
    {
        std::cout << "✨ Status: Normal" << std::endl;
        return;
    }
    
    std::cout << "⚡ Status Effects: ";
    if (isPoisoned)
        std::cout << "🤢[POISONED:" << poisonDuration << "] ";
    if (isBurning)
        std::cout << "🔥[BURNING:" << burnDuration << "] ";
    if (isStunned)
        std::cout << "⚡[STUNNED:" << stunDuration << "] ";
    if (isFrozen)
        std::cout << "❄️[FROZEN:" << freezeDuration << "] ";
    if (isShielded)
        std::cout << "🛡️[SHIELDED:" << shieldDuration << "] ";
    std::cout << std::endl;
}

// ============================================
// === GARBAGE COLLECTION (FLOOR) ===
// ============================================

void Character::addToFloor(AMateria* m)
{
    if (!m)
        return;
    
    // Dacă floor-ul e plin, resize
    if (floorSize >= floorCapacity)
        resizeFloor();
    
    // Adaugă materia pe floor
    floor[floorSize] = m;
    floorSize++;
    
    std::cout << m->getType() << " added to floor." << std::endl;
}

void Character::cleanFloor()
{
    // Șterge toate materiile de pe floor
    for (int i = 0; i < floorSize; ++i)
    {
        if (floor[i])
        {
            delete floor[i];
            floor[i] = 0;
        }
    }
    floorSize = 0;
    std::cout << "Floor cleaned." << std::endl;
}

AMateria* Character::pickFromFloor(int idx)
{
    // Verifică index valid
    if (idx < 0 || idx >= floorSize || !floor[idx])
        return 0;
    
    // Ia materia de la index
    AMateria* picked = floor[idx];
    
    // Shift toate materiile după idx cu o poziție la stânga
    for (int i = idx; i < floorSize - 1; ++i)
        floor[i] = floor[i + 1];
    
    // Ultimul slot devine NULL
    floor[floorSize - 1] = 0;
    floorSize--;
    
    std::cout << "Picked up " << picked->getType() << " from floor." << std::endl;
    return picked;
}

void Character::displayFloor() const
{
    if (floorSize == 0)
    {
        std::cout << "Floor is empty." << std::endl;
        return;
    }
    
    std::cout << "\n=== FLOOR (Unequipped Materia) ===" << std::endl;
    for (int i = 0; i < floorSize; ++i)
    {
        if (floor[i])
        {
            std::cout << "[" << i << "] " << floor[i]->getType();
            std::cout << " (MP: " << floor[i]->getManaCost();
            std::cout << ", Power: " << floor[i]->getPower() << ")";
            std::cout << std::endl;
        }
    }
}

int Character::getFloorSize() const
{
    return floorSize;
}

void Character::equip(AMateria *m)
{
    if (!m)
        return;
    for (int i = 0; i < 4; ++i)
    {
        if (!inventory[i])
        {
            inventory[i] = m;
            return;
        }
    }
}

void Character::unequip(int idx)
{
    if (idx >= 0 && idx < 4 && inventory[idx])
    {
        // Adaugă materia pe floor în loc să o pierzi
        addToFloor(inventory[idx]);
        inventory[idx] = 0;
    }
}

void Character::use(int idx, ICharacter &target)
{
    if (idx >= 0 && idx < 4)
    {
        if (!inventory[idx])
        {
            // Slot gol - nu face nimic (pentru player e OK, pentru AI trebuie să aleagă altceva)
            return;
        }
        
        AMateria* materia = inventory[idx];
        
        // Verifică dacă are destul MP
        if (currentMP < materia->getManaCost())
        {
            std::cout << "Not enough MP to use " << materia->getType() << "!" << std::endl;
            return;
        }
        
        // Consumă MP
        consumeMP(materia->getManaCost());
        
        // Folosește materia
        materia->use(target);
    }
}

AMateria* Character::getMateriaAt(int idx) const
{
    if (idx >= 0 && idx < 4)
        return inventory[idx];
    return 0;
}

AMateria* Character::removeMateria(int idx)
{
    if (idx >= 0 && idx < 4 && inventory[idx])
    {
        AMateria* materia = inventory[idx];
        inventory[idx] = 0;  // Remove din inventory (fără delete!)
        return materia;
    }
    return 0;
}
