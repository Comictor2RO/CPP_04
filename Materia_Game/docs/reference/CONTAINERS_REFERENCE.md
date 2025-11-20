# 📦 Complete Reference - Containers and Data Structures

**Project**: CPP_04 - Exercise 03
**Standard**: C++98
**Date**: November 20, 2025

---

## 📋 Table of Contents

1. [Overview](#overview)
2. [Native Arrays](#native-arrays)
3. [std::string as Container](#stdstring-as-container)
4. [Pointers and Memory Management](#pointers-and-memory-management)
5. [Custom Data Structures](#custom-data-structures)
6. [Comparison with STL](#comparison-with-stl)
7. [Best Practices](#best-practices)

---

## 🎯 Overview

### Why Don't We Use Complex STL Containers?

This project **does not use** complex STL containers such as:
- ❌ `std::vector`
- ❌ `std::list`
- ❌ `std::map`
- ❌ `std::set`
- ❌ `std::queue`
- ❌ `std::stack`
- ❌ `std::deque`

### Reasons:

1. **Exercise requirements** - Demonstrate manual memory management
2. **Learning fundamentals** - Pointers, allocation/deallocation, deep copy
3. **Total control** - Exact understanding of memory and performance
4. **C++98 Basic** - Focus on OOP concepts, not STL

### What We Use Instead:

✅ **Native C++ arrays** - For fixed-size collections
✅ **std::string** - Simple container (allowed)
✅ **Pointers** - Manual memory management
✅ **Custom structures** - Own classes for organization

---

## 📊 Native Arrays

### 1. Inventory Array (Character)

**File**: `include/core/Character.hpp`

```cpp
class Character
{
private:
    AMateria* inventory[4];    // Fixed array of 4 pointers to AMateria
};
```

#### Characteristics:
- **Size**: Fixed (4 elements)
- **Type**: Array of pointers (`AMateria*`)
- **Purpose**: Store materia equipped by character

#### Operations:

##### Initialization:
```cpp
Character::Character(std::string const &name) : name(name)
{
    for (int i = 0; i < 4; ++i)
        inventory[i] = NULL;
}
```

##### Add Element (equip):
```cpp
void Character::equip(AMateria* m)
{
    if (!m)
        return;
    
    for (int i = 0; i < 4; ++i)
    {
        if (inventory[i] == NULL)
        {
            inventory[i] = m;
            std::cout << "Equipped " << m->getType() << " in slot " << i << std::endl;
            return;
        }
    }
    
    std::cout << "Inventory full!" << std::endl;
}
```

##### Remove Element (unequip):
```cpp
void Character::unequip(int idx)
{
    if (idx >= 0 && idx < 4 && inventory[idx] != NULL)
    {
        std::cout << "Unequipped " << inventory[idx]->getType() << std::endl;
        inventory[idx] = NULL;  // NO delete! Responsibility is external
    }
}
```

##### Iteration:
```cpp
void Character::displayInventory() const
{
    for (int i = 0; i < 4; ++i)
    {
        if (inventory[i] != NULL)
            std::cout << i << ": " << inventory[i]->getType() << std::endl;
        else
            std::cout << i << ": empty" << std::endl;
    }
}
```

##### Cleanup (destructor):
```cpp
Character::~Character()
{
    for (int i = 0; i < 4; ++i)
    {
        if (inventory[i] != NULL)
        {
            delete inventory[i];
            inventory[i] = NULL;
        }
    }
}
```

##### Deep Copy (copy constructor):
```cpp
Character::Character(const Character &other) : name(other.name)
{
    for (int i = 0; i < 4; ++i)
    {
        if (other.inventory[i] != NULL)
            inventory[i] = other.inventory[i]->clone();
        else
            inventory[i] = NULL;
    }
}
```

---

### 2. Materia Templates Array (MateriaSource)

**File**: `include/core/MateriaSource.hpp`

```cpp
class MateriaSource : public IMateriaSource
{
private:
    AMateria* materias[4];    // Array of templates
};
```

#### Characteristics:
- **Size**: Fixed (4 templates)
- **Type**: Array of pointers to AMateria
- **Purpose**: Store "recipes" for creating new materia

#### Operations:

##### Learn Materia:
```cpp
void MateriaSource::learnMateria(AMateria* m)
{
    if (!m)
        return;
    
    for (int i = 0; i < 4; ++i)
    {
        if (materias[i] == NULL)
        {
            materias[i] = m->clone();  // Save a CLONE
            return;
        }
    }
}
```

##### Create Materia:
```cpp
AMateria* MateriaSource::createMateria(std::string const &type)
{
    for (int i = 0; i < 4; ++i)
    {
        if (materias[i] != NULL && materias[i]->getType() == type)
            return materias[i]->clone();  // Return a CLONE
    }
    return NULL;
}
```

---

### 3. Temporary Arrays (GameMenu)

**File**: `src/game/GameMenu.cpp`

#### Arrays for Materia Selection:
```cpp
std::string types[] = {"ice", "fire", "lightning", "poison", "shield", "cure"};
```

**Usage**:
```cpp
if (choice >= 1 && choice <= 6)
{
    std::string selectedType = types[choice - 1];
    // ... use selected type
}
```

#### Arrays for Enemy Generation (Tier System):

```cpp
// TIER 1: Level 1-4
std::string tier1[] = {"Goblin", "Wolf"};
enemyType = tier1[Utils::getRandomNumber(0, 1)];

// TIER 2: Level 5-9
std::string tier2[] = {"Goblin", "Wolf", "Orc", "Dark Elf"};
enemyType = tier2[Utils::getRandomNumber(0, 3)];

// TIER 3: Level 10-24
std::string tier3[] = {"Orc", "Dark Elf", "Troll", "Dark Mage"};
enemyType = tier3[Utils::getRandomNumber(0, 3)];

// ... and so on
```

**Characteristics**:
- Temporary (local in function)
- Fixed size at compile time
- Used for random selection

---

## 🔤 std::string as Container

### Characteristics:

`std::string` is technically an STL container, but is **allowed and recommended** in C++98 for:
- Text manipulation
- No manual memory management required for characters
- Simple and safe interface

### Uses in Project:

#### 1. Storing Names:
```cpp
class Character
{
private:
    std::string name;    // Character name
};
```

#### 2. Storing Types:
```cpp
class AMateria
{
protected:
    std::string type;         // Materia type ("ice", "fire", etc.)
    std::string effectType;   // Effect type ("freeze", "burn", etc.)
};
```

#### 3. Storing Messages:
```cpp
std::string message = "You found a treasure chest!";
std::cout << message << std::endl;
```

#### 4. Comparisons:
```cpp
if (type == "ice")
    applyFreezeEffect();
else if (type == "fire")
    applyBurnEffect();
```

#### 5. Concatenations:
```cpp
std::string fullMessage = name + " used " + materia->getType() + "!";
```

### std::string Methods Used:

| Method | Purpose | Example |
|--------|---------|---------|
| `length()` | Length | `if (name.length() > 10)` |
| `empty()` | Check if empty | `if (!type.empty())` |
| `c_str()` | Convert to C-string | `printf("%s", name.c_str());` |
| `operator+` | Concatenation | `full = first + last;` |
| `operator==` | Comparison | `if (type == "ice")` |

---

## 👉 Pointers and Memory Management

### Usage Patterns:

#### 1. Single Object Pointer

```cpp
// Allocation
AMateria* ice = new Ice();

// Usage
ice->use(target);

// Deallocation
delete ice;
ice = NULL;
```

#### 2. Pointer in Structure

```cpp
class Character
{
private:
    AMateria* inventory[4];    // Array of pointers
    
public:
    ~Character()
    {
        // Cleanup
        for (int i = 0; i < 4; ++i)
        {
            if (inventory[i] != NULL)
            {
                delete inventory[i];
                inventory[i] = NULL;
            }
        }
    }
};
```

#### 3. Factory Pattern (Returning Pointers)

```cpp
AMateria* MateriaSource::createMateria(std::string const &type)
{
    // Search for template
    for (int i = 0; i < 4; ++i)
    {
        if (materias[i] != NULL && materias[i]->getType() == type)
            return materias[i]->clone();  // Return pointer to new object
    }
    return NULL;  // Return NULL if not found
}
```

#### 4. Prototype Pattern (Cloning)

```cpp
class Ice : public AMateria
{
public:
    AMateria* clone() const
    {
        return new Ice(*this);  // Return pointer to copy
    }
};
```

### Ownership Rules:

| Situation | Responsibility | Note |
|-----------|----------------|------|
| `equip(AMateria* m)` | Character becomes owner | Will delete in destructor |
| `unequip(int idx)` | **NO** delete | Caller is responsible |
| `createMateria()` | Returns ownership | Caller must delete |
| `learnMateria()` | Clone internal | Safe to delete original |
| `clone()` | Returns ownership | New object, must delete |

---

## 🏗️ Custom Data Structures

### 1. Character Stats (Embedded in Character Class)

```cpp
class Character
{
private:
    // Health & Mana
    int currentHP;
    int maxHP;
    int currentMP;
    int maxMP;
    
    // Combat Stats
    int attack;
    int defense;
    int magicPower;
    int luck;
    
    // Progression
    int level;
    int experience;
    int gold;
    
    // Status Effects
    int frozenTurns;
    int stunnedTurns;
    int shieldTurns;
    int poisonTurns;
    int burnTurns;
    int poisonDamage;
    int burnDamage;
};
```

**Note**: Not a separate structure, but members of Character class.

### 2. Materia Properties (Embedded in AMateria Class)

```cpp
class AMateria
{
protected:
    std::string type;
    int manaCost;
    int baseMana;
    int power;
    int basePower;
    std::string effectType;
    int effectDuration;
    int level;
    int maxLevel;
};
```

### 3. Achievement Tracking (in Achievement Class)

```cpp
class Achievement
{
private:
    // Boolean flags for each achievement
    bool firstBlood;
    bool level10;
    bool bossSlayer;
    bool rich;
    bool masterCrafter;
    // ... etc
    
    // Counters
    int enemiesKilled;
    int bossesKilled;
    int materiasCrafted;
};
```

---

## 🆚 Comparison with STL

### If we used STL:

#### Character Inventory:

**With Native Array (current)**:
```cpp
AMateria* inventory[4];

// Add
for (int i = 0; i < 4; ++i)
{
    if (inventory[i] == NULL)
    {
        inventory[i] = m;
        break;
    }
}
```

**With std::vector (STL alternative)**:
```cpp
std::vector<AMateria*> inventory;

// Add
if (inventory.size() < 4)
    inventory.push_back(m);
```

#### Native Array Advantages:
✅ Fixed size guaranteed
✅ Less overhead
✅ Total control over memory
✅ Easier to understand for learning

#### std::vector Advantages:
✅ Dynamic size
✅ Convenient methods (push_back, erase, etc.)
✅ Iterators
✅ Exception safety

---

### MateriaSource Templates:

**With Native Array (current)**:
```cpp
AMateria* materias[4];

// Search
for (int i = 0; i < 4; ++i)
{
    if (materias[i] != NULL && materias[i]->getType() == type)
        return materias[i]->clone();
}
```

**With std::map (STL alternative)**:
```cpp
std::map<std::string, AMateria*> materias;

// Search
if (materias.find(type) != materias.end())
    return materias[type]->clone();
```

#### Native Array Advantages:
✅ Simple and direct
✅ Predictable performance
✅ No hash/tree overhead

#### std::map Advantages:
✅ O(log n) search
✅ No manual iteration needed
✅ Automatic unique keys

---

## ✅ Best Practices

### 1. Correct Initialization

```cpp
// GOOD ✅
Character::Character() : name("Unknown")
{
    for (int i = 0; i < 4; ++i)
        inventory[i] = NULL;
}

// BAD ❌
Character::Character() : name("Unknown")
{
    // inventory uninitialized - garbage pointers!
}
```

### 2. NULL Checks

```cpp
// GOOD ✅
if (inventory[i] != NULL)
{
    inventory[i]->use(target);
}

// BAD ❌
inventory[i]->use(target);  // Crash if NULL!
```

### 3. Deep Copy

```cpp
// GOOD ✅ - Deep copy
Character::Character(const Character &other)
{
    for (int i = 0; i < 4; ++i)
    {
        if (other.inventory[i] != NULL)
            inventory[i] = other.inventory[i]->clone();
        else
            inventory[i] = NULL;
    }
}

// BAD ❌ - Shallow copy
Character::Character(const Character &other)
{
    for (int i = 0; i < 4; ++i)
        inventory[i] = other.inventory[i];  // Both will point to same object!
}
```

### 4. Cleanup in Destructor

```cpp
// GOOD ✅
~Character()
{
    for (int i = 0; i < 4; ++i)
    {
        if (inventory[i] != NULL)
        {
            delete inventory[i];
            inventory[i] = NULL;
        }
    }
}

// BAD ❌
~Character()
{
    // No cleanup - MEMORY LEAK!
}
```

### 5. Bounds Checking

```cpp
// GOOD ✅
void Character::use(int idx, ICharacter& target)
{
    if (idx < 0 || idx >= 4)
    {
        std::cout << "Invalid index!" << std::endl;
        return;
    }
    
    if (inventory[idx] != NULL)
        inventory[idx]->use(target);
}

// BAD ❌
void Character::use(int idx, ICharacter& target)
{
    inventory[idx]->use(target);  // Can access invalid memory!
}
```

---

## 📊 Complexity and Performance

### Native Arrays:

| Operation | Complexity | Note |
|-----------|------------|------|
| Access by index | O(1) | Direct access |
| Search | O(n) | Must iterate |
| Insert | O(n) | Must find first free slot |
| Delete | O(1) | Set to NULL |
| Iteration | O(n) | Loop through all elements |

### Memory:

```cpp
AMateria* inventory[4];
// Memory: 4 * sizeof(pointer) = 4 * 8 bytes = 32 bytes (on 64-bit)
```

---

## 🎓 Learnings

### What We Learned from This Approach:

1. **Manual Memory Management**
   - When and where to `new`
   - When and where to `delete`
   - Avoiding memory leaks

2. **Deep vs Shallow Copy**
   - Why shallow copy is dangerous with pointers
   - How to correctly implement copy constructor and operator=

3. **Ownership and Responsibility**
   - Who is responsible for delete
   - Clear documentation of ownership

4. **Limitations and Trade-offs**
   - Fixed vs dynamic arrays
   - Simplicity vs flexibility

---

## 📝 Conclusion

Although this project **does not use** complex STL containers, it demonstrates:

✅ Correct use of native arrays
✅ Manual memory management with pointers
✅ std::string as only "allowed" STL container
✅ Custom data structures integrated in classes
✅ Best practices to avoid memory leaks

This approach provides deep understanding of fundamental concepts before moving to STL.

---

