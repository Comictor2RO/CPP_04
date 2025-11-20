# 🔧 Complete Reference - Custom Functions and Methods

**Project**: CPP_04 - Exercise 03
**Standard**: C++98
**Date**: November 20, 2025

---

## 📋 Table of Contents

1. [Functions from AMateria Class](#functions-from-amateria-class)
2. [Functions from Character Class](#functions-from-character-class)
3. [Functions from Enemy Class](#functions-from-enemy-class)
4. [Functions from Boss Class](#functions-from-boss-class)
5. [Functions from CombatSystem](#functions-from-combatsystem)
6. [Functions from GameMenu](#functions-from-gamemenu)
7. [Functions from Shop](#functions-from-shop)
8. [Functions from Utils](#functions-from-utils)
9. [Functions from MateriaRecipe](#functions-from-materiarecipe)
10. [Functions from Achievement](#functions-from-achievement)

---

## 🎯 Functions from AMateria Class

**File**: `include/core/AMateria.hpp`, `src/core/AMateria.cpp`

### Constructors and Destructors

```cpp
AMateria(std::string const &type);
AMateria(const AMateria &other);
virtual ~AMateria();
```

### Public Methods

| Method | Return Type | Description |
|--------|-------------|-------------|
| `getType()` | `std::string const&` | Returns materia type |
| `clone()` | `AMateria*` | Clones materia (pure virtual) |
| `use(ICharacter& target)` | `void` | Uses materia on target |
| `getManaCost()` | `int` | Returns mana cost |
| `getPower()` | `int` | Returns materia power |
| `getEffectType()` | `std::string const&` | Returns effect type |
| `getEffectDuration()` | `int` | Returns effect duration |
| `getLevel()` | `int` | Returns materia level |
| `upgrade()` | `bool` | Upgrades materia |
| `canUpgrade()` | `bool` | Checks if can be upgraded |
| `getUpgradeCost()` | `int` | Returns upgrade cost |
| `getDescription()` | `std::string` | Returns materia description |
| `displayInfo()` | `void` | Displays materia information |

### Usage Examples

```cpp
// Create materia
AMateria* ice = new Ice();

// Use
ice->use(enemy);

// Check upgrade
if (ice->canUpgrade())
{
    int cost = ice->getUpgradeCost();
    if (player.getGold() >= cost)
    {
        player.spendGold(cost);
        ice->upgrade();
    }
}

// Display info
ice->displayInfo();

// Clone
AMateria* copy = ice->clone();
```

---

## 👤 Functions from Character Class

**File**: `include/core/Character.hpp`, `src/core/Character.cpp`

### Constructors and Destructors

```cpp
Character(std::string const &name);
Character(const Character &other);
~Character();
```

### Basic Methods

| Method | Return Type | Description |
|--------|-------------|-------------|
| `getName()` | `std::string const&` | Returns name |
| `equip(AMateria* m)` | `void` | Equips a materia |
| `unequip(int idx)` | `void` | Unequips materia at index |
| `use(int idx, ICharacter& target)` | `void` | Uses materia at index |

### Combat Methods

| Method | Return Type | Description |
|--------|-------------|-------------|
| `takeDamage(int damage)` | `void` | Takes damage |
| `heal(int amount)` | `void` | Heals HP |
| `restoreMP(int amount)` | `void` | Restores MP |
| `useMP(int amount)` | `bool` | Consumes MP (returns success) |
| `attack(ICharacter* target)` | `int` | Physical attack (returns damage) |
| `isAlive()` | `bool` | Checks if alive |
| `isDead()` | `bool` | Checks if dead |

### Stat Methods

| Method | Return Type | Description |
|--------|-------------|-------------|
| `getCurrentHP()` | `int` | Current HP |
| `getMaxHP()` | `int` | Maximum HP |
| `getCurrentMP()` | `int` | Current MP |
| `getMaxMP()` | `int` | Maximum MP |
| `getAttack()` | `int` | Attack value |
| `getDefense()` | `int` | Defense value |
| `getMagicPower()` | `int` | Magic power |
| `getLevel()` | `int` | Character level |
| `getExperience()` | `int` | Current XP |
| `getGold()` | `int` | Current gold |
| `getLuck()` | `int` | Luck (for crit) |
| `getCritChance()` | `int` | Crit chance % |

### Progression Methods

| Method | Return Type | Description |
|--------|-------------|-------------|
| `gainExperience(int xp)` | `void` | Adds XP (can level up) |
| `gainGold(int amount)` | `void` | Adds gold |
| `spendGold(int amount)` | `bool` | Spends gold |
| `levelUp()` | `void` | Increases level |
| `getXPNeeded()` | `int` | XP needed for next level |

### Status Effects Methods

| Method | Return Type | Description |
|--------|-------------|-------------|
| `hasStatusEffect(std::string const& effect)` | `bool` | Checks if has effect |
| `applyStatusEffect(std::string const& effect, int duration)` | `void` | Applies effect |
| `removeStatusEffect(std::string const& effect)` | `void` | Removes effect |
| `isFrozen()` | `bool` | Checks if frozen |
| `isStunned()` | `bool` | Checks if stunned |
| `isPoisoned()` | `bool` | Checks if poisoned |
| `isBurning()` | `bool` | Checks if burning |
| `hasShield()` | `bool` | Checks if has shield |
| `getShieldTurns()` | `int` | Returns remaining shield turns |
| `updateStatusEffects()` | `void` | Updates effects (each turn) |

### Display Methods

| Method | Return Type | Description |
|--------|-------------|-------------|
| `displayStats()` | `void` | Displays complete stats |
| `displayHealthBar()` | `void` | Displays HP/MP bar |
| `displayInventory()` | `void` | Displays inventory |
| `displayStatusEffects()` | `void` | Displays active effects |

### Usage Examples

```cpp
// Create character
Character* player = new Character("Hero");

// Combat
int damage = player->attack(enemy);
player->takeDamage(20);
player->heal(30);

// Materia
AMateria* ice = new Ice();
player->equip(ice);
player->use(0, *enemy);  // Use slot 0

// Status effects
if (player->isPoisoned())
    std::cout << "Player is poisoned!" << std::endl;

player->applyStatusEffect("shield", 3);
if (player->hasShield())
    std::cout << "Player has shield!" << std::endl;

// Progression
player->gainExperience(50);
player->gainGold(100);

// Display
player->displayStats();
player->displayHealthBar();
```

---

## 👹 Functions from Enemy Class

**File**: `include/combat/Enemy.hpp`, `src/combat/Enemy.cpp`

### Constructors

```cpp
Enemy(std::string const &name, int level);
```

### Specific Methods

| Method | Return Type | Description |
|--------|-------------|-------------|
| `getRewardXP()` | `int` | XP given on death |
| `getRewardGold()` | `int` | Gold given on death |
| `getEnemyType()` | `std::string` | Enemy type |
| `chooseMateriaToUse()` | `int` | AI - chooses materia to use |
| `shouldUseMateria()` | `bool` | AI - decides if use materia |

### AI Behavior

Enemy has AI that decides:
- When to use materia vs physical attacks
- Which materia to use (heal when HP < 30%, shield when needed)
- When to physical attack

### Usage Examples

```cpp
// Create enemy
Enemy* goblin = new Enemy("Goblin", 3);

// Combat
int damage = goblin->attack(player);

// AI decision
if (goblin->shouldUseMateria())
{
    int slot = goblin->chooseMateriaToUse();
    if (slot != -1)
        goblin->use(slot, *player);
}

// Reward
if (goblin->isDead())
{
    int xp = goblin->getRewardXP();
    int gold = goblin->getRewardGold();
    player->gainExperience(xp);
    player->gainGold(gold);
}
```

---

## 👑 Functions from Boss Class

**File**: `include/combat/Boss.hpp`, `src/combat/Boss.cpp`

### Constructors

```cpp
Boss(std::string const &name, int level);
```

### Specific Features

Boss inherits from Enemy but has:
- Much higher HP
- Higher damage
- Larger rewards (3x XP, 5x Gold)
- More intelligent AI

---

## ⚔️ Functions from CombatSystem

**File**: `include/combat/CombatSystem.hpp`, `src/combat/CombatSystem.cpp`

### Static Methods

| Method | Return Type | Description |
|--------|-------------|-------------|
| `startBattle(Character* player, Enemy* enemy)` | `void` | Starts a battle |
| `playerTurn(Character* player, Enemy* enemy)` | `bool` | Player turn |
| `enemyTurn(Character* player, Enemy* enemy)` | `void` | Enemy turn |
| `calculateDamage(Character* attacker, Character* defender, int baseDamage)` | `int` | Calculates damage |
| `checkCriticalHit(Character* attacker)` | `bool` | Checks crit |
| `displayBattleStatus(Character* player, Enemy* enemy)` | `void` | Displays battle status |

### Usage Examples

```cpp
Enemy* orc = new Enemy("Orc", 5);
CombatSystem::startBattle(player, orc);
// Starts battle - manages all turns automatically
```

---

## 🎮 Functions from GameMenu

**File**: `include/game/GameMenu.hpp`, `src/game/GameMenu.cpp`

### Main Methods

| Method | Return Type | Description |
|--------|-------------|-------------|
| `start()` | `void` | Starts game |
| `mainMenu()` | `void` | Main menu |
| `exploreWorld()` | `void` | Explores world |
| `visitShop()` | `void` | Visits shop |
| `manageInventory()` | `void` | Manages inventory |
| `craftMateria()` | `void` | Crafts materia |
| `encounterRandomEnemy()` | `Enemy*` | Generates random enemy |
| `encounterBoss()` | `void` | Fights boss |
| `displayTutorial()` | `void` | Displays tutorial |
| `viewAchievements()` | `void` | Views achievements |

---

## 🏪 Functions from Shop

**File**: `include/game/Shop.hpp`, `src/game/Shop.cpp`

### Public Methods

| Method | Return Type | Description |
|--------|-------------|-------------|
| `displayShop()` | `void` | Displays shop |
| `buyMateria(Character* player, IMateriaSource* source)` | `void` | Buys materia |
| `upgradeMateria(Character* player)` | `void` | Upgrades materia |
| `buyPotion(Character* player)` | `void` | Buys potions |
| `getPrice(std::string const& type)` | `int` | Returns price |

---

## 🛠️ Functions from Utils

**File**: `include/utils/Utils.hpp`, `src/utils/Utils.cpp`

### Static Utility Functions

| Function | Return Type | Description |
|----------|-------------|-------------|
| `clearScreen()` | `void` | Clears screen |
| `pressEnterToContinue()` | `void` | Waits for Enter |
| `getValidatedInput(int min, int max)` | `int` | Validated input |
| `getRandomNumber(int min, int max)` | `int` | Random number in range |
| `displayProgressBar(int current, int max, int width)` | `void` | Displays progress bar |
| `displayColorText(std::string text, std::string color)` | `void` | Colored text |
| `centerText(std::string text, int width)` | `std::string` | Centers text |

### Usage Examples

```cpp
// Clear screen
Utils::clearScreen();

// Validated input
int choice = Utils::getValidatedInput(1, 5);  // Only 1-5

// Random
int damage = Utils::getRandomNumber(10, 20);

// Progress bar
Utils::displayProgressBar(player->getCurrentHP(), player->getMaxHP(), 30);

// Wait for Enter
Utils::pressEnterToContinue();
```

---

## 🧪 Functions from MateriaRecipe

**File**: `include/materia/MateriaRecipe.hpp`, `src/materia/MateriaRecipe.cpp`

### Static Methods

| Method | Return Type | Description |
|--------|-------------|-------------|
| `displayRecipes()` | `void` | Displays all recipes |
| `canCraft(Character* player, int recipeId)` | `bool` | Checks if can craft |
| `craft(Character* player, int recipeId)` | `AMateria*` | Crafts materia |
| `getRecipeName(int recipeId)` | `std::string` | Recipe name |
| `getIngredients(int recipeId)` | `std::string` | Required ingredients |

### Available Recipes

| ID | Materia | Ingredients |
|----|---------|-------------|
| 1 | Blizzard | Ice + Ice |
| 2 | Inferno | Fire + Fire |
| 3 | ThunderStorm | Lightning + Lightning |
| 4 | ToxicCloud | Poison + Poison |
| 5 | HolyLight | Cure + Cure |
| 6 | MagmaBurst | Fire + Ice |
| 7 | Plague | Fire + Poison |
| 8 | FrostLightning | Ice + Lightning |

### Usage Examples

```cpp
// Display recipes
MateriaRecipe::displayRecipes();

// Check
if (MateriaRecipe::canCraft(player, 1))  // Blizzard
{
    AMateria* blizzard = MateriaRecipe::craft(player, 1);
    player->equip(blizzard);
}
```

---

## 🏆 Functions from Achievement

**File**: `include/game/Achievement.hpp`, `src/game/Achievement.cpp`

### Public Methods

| Method | Return Type | Description |
|--------|-------------|-------------|
| `checkAchievements(Character* player)` | `void` | Checks achievements |
| `displayAchievements()` | `void` | Displays all achievements |
| `hasAchievement(std::string const& name)` | `bool` | Checks if has achievement |
| `unlockAchievement(std::string const& name)` | `void` | Unlocks achievement |

### Available Achievements

- First Blood (kill first enemy)
- Level 10 (reach level 10)
- Boss Slayer (kill a boss)
- Rich (accumulate 1000+ gold)
- Master Crafter (craft 10 materia)
- and many more...

---

## 📊 Function Statistics

### Total Functions/Methods in Project

| Category | Number of Functions |
|----------|---------------------|
| AMateria (+ derived) | 15+ per class |
| Character | 60+ methods |
| Enemy | 20+ methods |
| CombatSystem | 6 static methods |
| GameMenu | 15+ methods |
| Shop | 5 methods |
| Utils | 8 static functions |
| MateriaRecipe | 5 static methods |
| Achievement | 4 methods |

**Total estimated**: 250+ custom functions/methods in entire project!

---

## 🎯 Most Important Functions

### Top 10 Essential Functions

1. **Character::use()** - Uses materia in combat
2. **Character::takeDamage()** - Takes damage
3. **CombatSystem::startBattle()** - Main combat logic
4. **GameMenu::mainMenu()** - Main menu
5. **Enemy::chooseMateriaToUse()** - Enemy AI
6. **MateriaRecipe::craft()** - Crafting system
7. **Shop::buyMateria()** - Buy materia
8. **Utils::getValidatedInput()** - Safe input
9. **Character::gainExperience()** - Progression
10. **AMateria::clone()** - Prototype Pattern

---

## 📝 Conclusion

The project contains a complex system of functions and methods organized in:
- **Base classes** (AMateria, Character, etc.)
- **Game systems** (Combat, Shop, Crafting)
- **Utilities** (Utils, Achievement)
- **AI** (Enemy decision making)

All functions are documented and follow C++98 OOP principles.

---
