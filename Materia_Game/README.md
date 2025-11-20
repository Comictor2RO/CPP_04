# 🎮 Materia Combat System - RPG Game

<div align="center">

**A Full-Featured RPG Game Built with C++98**  
*Advanced OOP, Design Patterns & Memory Management Demonstration*

[![C++98](https://img.shields.io/badge/C%2B%2B-98-blue.svg)](https://en.wikipedia.org/wiki/C%2B%2B98)
[![Build](https://img.shields.io/badge/build-passing-brightgreen.svg)]()
[![License](https://img.shields.io/badge/license-MIT-green.svg)]()

[Features](#-features) • [Quick Start](#-quick-start) • [Gameplay](#-gameplay) • [Documentation](#-documentation) • [Architecture](#-architecture)

</div>

---

## 📋 Table of Contents

- [About the Project](#-about-the-project)
- [Features](#-features)
- [Quick Start](#-quick-start)
- [Project Structure](#-project-structure)
- [Gameplay](#-gameplay)
- [Technical Architecture](#-technical-architecture)
- [Documentation](#-documentation)
- [Development](#-development)
- [License](#-license)

---

## 🎯 About the Project

### Overview

**Materia Combat System** is a fully functional turn-based RPG game developed in C++98 as an extension of Exercise 03 from the CPP_04 module (42 School). The project demonstrates practical implementation of advanced object-oriented programming concepts.

### What Is This Project?

Starting from a basic exercise about **interfaces** and **polymorphism**, the project evolved into a complex game system that includes:

- ⚔️ Complete turn-based combat system
- 🔮 14+ types of materia (spells) with unique effects
- 👹 12+ enemy types with intelligent AI
- 🏪 Shop system for purchasing and upgrades
- 🧪 Crafting system for advanced materia
- 🏆 Achievement system
- 📊 Complex progression (XP, level-up, stats)
- 💾 Memory management without memory leaks

### Statistics

```
📝 Lines of Code:        3500+
📁 Source Files:         54 (.cpp + .hpp)
🎨 Classes:              30+
🔧 Functions/Methods:    250+
📚 Documentation:        20+ MD files
⏱️  Development Time:    40+ hours
```

### Technologies

- **Language**: C++98 (ISO/IEC 14882:1998 Standard)
- **Compiler**: g++ with flags `-Wall -Wextra -Werror`
- **Build System**: GNU Make
- **Platform**: Linux/macOS/Unix

---

## ✨ Features

### 🎮 Core Gameplay

| Feature | Description | Status |
|---------|-------------|--------|
| **Combat System** | Turn-based combat with complex damage calculations | ✅ |
| **14 Materia** | Ice, Fire, Lightning, Cure, Poison, Shield + 8 advanced | ✅ |
| **Status Effects** | Freeze, Burn, Stun, Poison, Shield | ✅ |
| **12+ Enemies** | From Goblin to Elder Dragon | ✅ |
| **Boss Battles** | Epic fights with powerful bosses | ✅ |

### 📊 RPG Systems

| Feature | Description | Status |
|---------|-------------|--------|
| **Character Stats** | HP, MP, Attack, Defense, Magic Power, Luck | ✅ |
| **Level System** | XP progression with dynamic scaling (1-100) | ✅ |
| **Gold Economy** | Earn, spend, manage resources | ✅ |
| **Equipment** | 4-slot inventory system | ✅ |
| **Critical Hits** | Luck-based crit chance system | ✅ |

### 🏪 Game Features

| Feature | Description | Status |
|---------|-------------|--------|
| **Shop System** | Buy materia, upgrades, potions | ✅ |
| **Crafting** | 8 recipes for advanced materia | ✅ |
| **Achievements** | 15+ achievements to unlock | ✅ |
| **Difficulty** | 3 levels (Easy, Normal, Hard) | ✅ |
| **Tutorial** | Interactive guide for beginners | ✅ |

### 🎨 UI/UX

- ✅ ASCII Art for intro and menus
- ✅ Professional formatting with box-drawing characters
- ✅ Color coding for different information types
- ✅ Progress bars for HP/MP/XP
- ✅ Emojis for visual context (❤️ HP, 💙 MP, ⚔️ Attack, etc.)
- ✅ Clear screen and input validation

### 🔧 Technical Features

- ✅ **OOP Design** - Inheritance, Polymorphism, Encapsulation
- ✅ **Design Patterns** - Prototype, Factory, Singleton
- ✅ **Memory Management** - Zero memory leaks (verified with Valgrind)
- ✅ **AI System** - Enemy decision making
- ✅ **Balance System** - All values optimized

---

## 🚀 Quick Start

### Prerequisites

```bash
# Linux/macOS
sudo apt-get install build-essential  # Ubuntu/Debian
# or
sudo yum install gcc-c++ make         # CentOS/RHEL
# or
xcode-select --install                # macOS
```

### Installation

```bash
# 1. Clone repository
git clone <repo-url>
cd CPP_04/ex03

# 2. Build
make

# 3. Run
./bin/materia_game
```

### Make Commands

| Command | Description |
|---------|-------------|
| `make` | Compile the project |
| `make clean` | Remove object files |
| `make fclean` | Remove everything (objects + executable) |
| `make re` | Full recompilation (`fclean` + `make`) |
| `make run` | Compile and run automatically |

### First Run

```bash
$ make run

# You'll see:
╔════════════════════════════════════════╗
║     MATERIA COMBAT SYSTEM v2.0         ║
║     Welcome to the Adventure!          ║
╚════════════════════════════════════════╝

Enter your character name: Hero
Character created successfully!

[Main Menu appears]
```

---

## 📁 Project Structure

### Overview

The project is organized in a professional modular structure:

```
ex03/
│
├── 📄 Makefile                    # Modern build system
├── 📄 README.md                   # This file
├── 📄 STRUCTURE.md                # Detailed structure documentation
├── 📄 REORGANIZATION_SUMMARY.md   # Reorganization details
│
├── 📁 include/                    # Headers (.hpp)
│   ├── core/                      # Fundamental classes
│   │   ├── AMateria.hpp           # Abstract materia class
│   │   ├── ICharacter.hpp         # Character interface
│   │   ├── Character.hpp          # Character implementation
│   │   ├── IMateriaSource.hpp     # Materia source interface
│   │   └── MateriaSource.hpp      # Materia factory
│   │
│   ├── materia/                   # Materia system
│   │   ├── basic/                 # Basic materia
│   │   │   ├── Ice.hpp            # ❄️  Damage + Freeze
│   │   │   ├── Cure.hpp           # ✨ Healing
│   │   │   ├── Fire.hpp           # 🔥 Damage + Burn
│   │   │   └── Lightning.hpp      # ⚡ Damage + Stun
│   │   │
│   │   ├── advanced/              # Advanced materia (crafted)
│   │   │   ├── Blizzard.hpp       # ❄️❄️ Ice storm
│   │   │   ├── Inferno.hpp        # 🔥🔥 Fire explosion
│   │   │   ├── ThunderStorm.hpp   # ⚡⚡ Lightning burst
│   │   │   ├── HolyLight.hpp      # 🌟 Mega healing
│   │   │   ├── Poison.hpp         # 🧪 DoT
│   │   │   ├── Plague.hpp         # 💀 Burn + Poison
│   │   │   ├── ToxicCloud.hpp     # ☠️  Strong poison
│   │   │   ├── FrostLightning.hpp # ❄️⚡ Freeze + Stun
│   │   │   ├── MagmaBurst.hpp     # 🌋 Fire + Ice
│   │   │   └── Shield.hpp         # 🛡️  Defense buff
│   │   │
│   │   └── MateriaRecipe.hpp      # Crafting recipes
│   │
│   ├── combat/                    # Combat system
│   │   ├── CombatSystem.hpp       # Battle logic
│   │   ├── Enemy.hpp              # Enemy AI
│   │   └── Boss.hpp               # Boss battles
│   │
│   ├── game/                      # Game systems
│   │   ├── GameMenu.hpp           # Main menu
│   │   ├── Shop.hpp               # Shop system
│   │   ├── Achievement.hpp        # Achievements
│   │   └── Difficulty.hpp         # Difficulty settings
│   │
│   └── utils/                     # Utilities
│       └── Utils.hpp              # Helper functions
│
├── 📁 src/                        # Source files (.cpp)
│   ├── core/                      # Core implementations
│   ├── materia/                   # Materia implementations
│   │   ├── basic/
│   │   └── advanced/
│   ├── combat/                    # Combat implementations
│   ├── game/                      # Game system implementations
│   ├── utils/                     # Utility implementations
│   └── main.cpp                   # Entry point
│
├── 📁 docs/                       # Documentation
│   └── reference/                 # 📚 API Reference
│       ├── LIBRARIES_REFERENCE.md # Standard libraries
│       ├── FUNCTIONS_REFERENCE.md # Functions and methods
│       ├── CONTAINERS_REFERENCE.md# Containers and structures
│       └── README.md              # Documentation index
│
├── 📁 backup/                     # Backup files
├── 📁 bin/                        # Executables (generated)
└── 📁 obj/                        # Object files (generated)
```

### File Count

- **Headers**: 27 files
- **Sources**: 27 files
- **Documentation**: 5 files
- **Total**: 60+ files

---

## 🎮 Gameplay

### Game Concept

You are an adventurer learning to use **Materia** (magical spells) to fight enemies. As you progress, you become stronger, unlock new materia, and face increasingly difficult enemies.

### Game Flow

```
START
  ↓
📝 Create Character (name)
  ↓
🎮 Main Menu
  ├─→ ⚔️  Explore World (fight enemies)
  ├─→ 🏪 Visit Shop (buy/upgrade materia)
  ├─→ 🧪 Craft Materia (combine for advanced)
  ├─→ 📊 View Stats (HP, MP, Level, etc.)
  ├─→ 🎒 Manage Inventory
  ├─→ 🏆 View Achievements
  ├─→ 📖 Tutorial
  └─→ 🚪 Exit Game
```

### Combat System

#### Turn Structure

```
BATTLE START
  ↓
┌─────────────────┐
│  PLAYER TURN    │
├─────────────────┤
│ 1. Physical     │ → Basic attack (uses Attack stat)
│ 2. Use Materia  │ → Magic (uses Magic Power, costs MP)
│ 3. Defend       │ → Reduce incoming damage
│ 4. Run Away     │ → Escape (50% chance)
└─────────────────┘
  ↓
Apply status effects (poison, burn, etc.)
  ↓
┌─────────────────┐
│  ENEMY TURN     │
├─────────────────┤
│ AI Decision:    │
│ - Physical      │
│ - Use Materia   │
│ - Heal          │
│ - Shield        │
└─────────────────┘
  ↓
Check victory conditions
  ↓
Repeat or End Battle
```

#### Damage Calculation

```cpp
baseDamage = attacker->getAttack()
defense = defender->getDefense()

// Defense reduction
actualDamage = baseDamage - (defense / 2)

// Critical Hit (luck-based)
if (criticalHit)
    actualDamage *= 2

// Status effect modifiers
if (shielded)
    actualDamage /= 2

finalDamage = max(actualDamage, 1)  // Minimum 1 damage
```

### Materia (Spells)

#### Basic Materia

| Materia | Element | Effect | MP Cost | Special Chance |
|---------|---------|--------|---------|----------------|
| ❄️  Ice | Cold | 25-35 damage | 15 MP | 20% freeze (1 turn) |
| 🔥 Fire | Fire | 30-40 damage | 20 MP | 50% burn (3 turns, 5 dmg/turn) |
| ⚡ Lightning | Electric | 35-45 damage | 25 MP | 40% stun (1 turn) |
| 🧪 Poison | Toxic | 15-20 damage | 18 MP | 80% poison (5 turns, 8 dmg/turn) |
| ✨ Cure | Holy | Heal 40-50 HP | 20 MP | - |
| 🛡️  Shield | Defense | +50% defense | 15 MP | 3 turns |

#### Advanced Materia (Crafted)

| Materia | Recipe | Effect | MP Cost |
|---------|--------|--------|---------|
| 🌨️  Blizzard | Ice + Ice | 60-80 dmg, 100% freeze 2 turns | 40 MP |
| 🔥🔥 Inferno | Fire + Fire | 70-90 dmg, 100% burn 3 turns | 45 MP |
| ⚡⚡ ThunderStorm | Lightning + Lightning | 80-100 dmg, 100% stun 2 turns | 50 MP |
| ☠️  ToxicCloud | Poison + Poison | 40-50 dmg, 100% poison 5 turns | 35 MP |
| 🌟 HolyLight | Cure + Cure | Heal 70-90 HP | 40 MP |
| 🌋 MagmaBurst | Fire + Ice | 50-70 dmg, burn OR freeze | 38 MP |
| 💀 Plague | Fire + Poison | 45-60 dmg, burn AND poison | 42 MP |
| ❄️⚡ FrostLightning | Ice + Lightning | 55-75 dmg, freeze AND stun | 48 MP |

### Enemy Types

#### Tier System (Progressive)

| Tier | Level Range | Enemies |
|------|-------------|---------|
| 1 | 1-4 | Goblin, Wolf |
| 2 | 5-9 | + Orc, Dark Elf |
| 3 | 10-24 | + Troll, Dark Mage |
| 4 | 25-44 | + Vampire, Werewolf |
| 5 | 45-74 | + Demon, Lich |
| 6 | 75+ | + Dragon, Elder Dragon |

#### Boss Battles

Bosses have:
- **3x HP** compared to normal enemies
- **1.5x Attack** and **1.5x Defense**
- **3x XP** reward
- **5x Gold** reward
- More intelligent AI

### Progression System

#### Experience and Level-up

```
Level 1:   0 XP needed
Level 2:   100 XP needed   (+100)
Level 3:   250 XP needed   (+150)
Level 4:   450 XP needed   (+200)
...
Level 10:  2850 XP needed
...
Level 50:  61750 XP needed
...
Level 100: 247500 XP needed

Formula: XP_needed = previous + (level * 50)
```

#### Stat Growth per Level

```cpp
maxHP += 20          // +20 HP per level
maxMP += 10          // +10 MP per level
attack += 3          // +3 Attack per level
defense += 2         // +2 Defense per level
magicPower += 2      // +2 Magic per level
luck += 1            // +1 Luck per level
```

### Shop System

#### Prices

| Item | Cost | Description |
|------|------|-------------|
| Ice | 50 gold | Basic ice materia |
| Fire | 60 gold | Basic fire materia |
| Lightning | 70 gold | Basic lightning materia |
| Poison | 65 gold | Basic poison materia |
| Shield | 55 gold | Basic shield materia |
| Cure | 50 gold | Basic healing materia |
| Health Potion | 30 gold | Restore 50 HP |
| Mana Potion | 40 gold | Restore 50 MP |
| Materia Upgrade | varies | Cost = level × 50 gold |

### Crafting System

#### Recipes

```
Ice + Ice = Blizzard
Fire + Fire = Inferno
Lightning + Lightning = ThunderStorm
Poison + Poison = ToxicCloud
Cure + Cure = HolyLight
Fire + Ice = MagmaBurst
Fire + Poison = Plague
Ice + Lightning = FrostLightning
```

**Note**: Crafting consumes both materia used as ingredients!

### Achievements

| 🏆 Achievement | Condition | Reward |
|---------------|-----------|--------|
| First Blood | Kill first enemy | - |
| Level 10 | Reach level 10 | - |
| Level 25 | Reach level 25 | - |
| Level 50 | Reach level 50 | - |
| Boss Slayer | Defeat a boss | - |
| Rich | Accumulate 1000+ gold | - |
| Master Crafter | Craft 10 materia | - |
| Spell Collector | Own all basic materia | - |
| Dragon Slayer | Defeat a dragon | - |
| Legendary | Reach level 100 | - |

---

## 🏗️ Technical Architecture

### Design Patterns

#### 1. **Prototype Pattern**

```cpp
class AMateria {
public:
    virtual AMateria* clone() const = 0;
};

class Ice : public AMateria {
public:
    AMateria* clone() const {
        return new Ice(*this);  // Copy constructor
    }
};
```

**Purpose**: Clone objects without knowing their exact type at compile time.

#### 2. **Factory Pattern**

```cpp
class MateriaSource : public IMateriaSource {
    AMateria* templates[4];
public:
    void learnMateria(AMateria* m);
    AMateria* createMateria(std::string const& type);
};
```

**Purpose**: Create objects based on type (string).

#### 3. **Strategy Pattern** (AI)

```cpp
class Enemy {
    int chooseMateriaToUse();  // AI decision
    bool shouldUseMateria();   // Strategy selection
};
```

**Purpose**: Different combat strategies for AI.

### Class Hierarchy

```
ICharacter (interface)
    ↓
Character (implementation)
    ↓
Enemy (specialized)
    ↓
Boss (even more specialized)

IMateriaSource (interface)
    ↓
MateriaSource (implementation)

AMateria (abstract class)
    ↓
├── Ice (basic)
├── Fire (basic)
├── Lightning (basic)
├── Cure (basic)
├── Poison (basic)
├── Shield (basic)
├── Blizzard (advanced)
├── Inferno (advanced)
├── ThunderStorm (advanced)
├── HolyLight (advanced)
├── ToxicCloud (advanced)
├── Plague (advanced)
├── MagmaBurst (advanced)
└── FrostLightning (advanced)
```

### Memory Management

#### Ownership Rules

| Operation | Ownership | Responsibility |
|-----------|-----------|----------------|
| `equip(AMateria*)` | Transfer to Character | Character deletes in destructor |
| `unequip(int idx)` | **NO** transfer | Caller must delete |
| `createMateria()` | Return new object | Caller must delete |
| `learnMateria()` | Clone internal | Safe to delete original |
| `clone()` | Return new object | Caller must delete |

#### Deep Copy Example

```cpp
Character::Character(const Character& other) : name(other.name) {
    for (int i = 0; i < 4; ++i) {
        if (other.inventory[i] != NULL)
            inventory[i] = other.inventory[i]->clone();  // Deep copy
        else
            inventory[i] = NULL;
    }
    // Copy all other members...
}
```

### Key Classes

#### Character

**Stats**:
- HP/MP (current + max)
- Attack, Defense, Magic Power, Luck
- Level, Experience, Gold

**Methods**:
- Combat: `attack()`, `takeDamage()`, `heal()`, `useMP()`
- Inventory: `equip()`, `unequip()`, `use()`
- Status: `applyStatusEffect()`, `hasStatusEffect()`, `updateStatusEffects()`
- Display: `displayStats()`, `displayHealthBar()`, `displayInventory()`

#### AMateria

**Properties**:
- Type, Power, Mana Cost
- Effect Type, Effect Duration
- Level (1-5 upgradeable)

**Methods**:
- `clone()` - Prototype pattern
- `use(ICharacter&)` - Apply effect
- `upgrade()` - Increase power
- `getDescription()` - Info text

#### Enemy

**Features**:
- Inherits from Character
- AI decision making
- Dynamic stats based on level
- Reward calculation (XP, Gold)

**AI**:
```cpp
if (HP < 30%)
    use(cure);
else if (!hasShield() && rand() < 30%)
    use(shield);
else if (shouldUseMateria())
    use(randomOffensiveMateria);
else
    physicalAttack();
```

---

## 📚 Documentation

### Technical Documentation

| Document | Description |
|----------|-------------|
| [docs/reference/README.md](docs/reference/README.md) | Documentation index |
| [docs/reference/LIBRARIES_REFERENCE.md](docs/reference/LIBRARIES_REFERENCE.md) | All C++ libraries used |
| [docs/reference/FUNCTIONS_REFERENCE.md](docs/reference/FUNCTIONS_REFERENCE.md) | Complete API (250+ functions) |
| [docs/reference/CONTAINERS_REFERENCE.md](docs/reference/CONTAINERS_REFERENCE.md) | Data structures & memory mgmt |

### Project Documentation

| Document | Description |
|----------|-------------|
| [STRUCTURE.md](STRUCTURE.md) | Detailed project structure |
| [REORGANIZATION_SUMMARY.md](REORGANIZATION_SUMMARY.md) | Reorganization details |

---

## 🛠️ Development

### Building from Source

```bash
# Clone repository
git clone <repo-url>
cd CPP_04/ex03

# Build
make

# Run
./bin/materia_game
```

### Debug Mode

```bash
# Compile with debug symbols
make CFLAGS="-Wall -Wextra -Werror -std=c++98 -g"

# Run with valgrind (memory leak check)
valgrind --leak-check=full ./bin/materia_game
```

### Code Style

- **Standard**: C++98 (ISO/IEC 14882:1998)
- **Naming**:
  - Classes: `PascalCase` (e.g., `Character`, `AMateria`)
  - Functions: `camelCase` (e.g., `takeDamage`, `getType`)
  - Members: `camelCase` (e.g., `currentHP`, `maxMP`)
  - Constants: `UPPER_CASE` (e.g., `MAX_INVENTORY`)

- **Files**:
  - Headers: `.hpp`
  - Sources: `.cpp`
  - One class per file pair

### Contributing

This is an educational project (42 School), but suggestions are welcome:

1. Fork repository
2. Create feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit changes (`git commit -m 'Add AmazingFeature'`)
4. Push to branch (`git push origin feature/AmazingFeature`)
5. Open Pull Request

---

## 📊 Project Stats

### Complexity Metrics

```
Cyclomatic Complexity:  Medium-High
Classes:                30+
Inheritance Depth:      3 levels max
Functions:              250+
Lines per Function:     20-50 avg
```

### Performance

```
Compilation Time:       ~5s (from scratch)
Runtime Memory:         < 10 MB
Startup Time:           Instant
```

### Code Quality

- ✅ Zero compiler warnings (`-Wall -Wextra -Werror`)
- ✅ Zero memory leaks (tested with Valgrind)
- ✅ Proper error handling
- ✅ Input validation
- ✅ Consistent code style
- ✅ Comprehensive documentation

---

## 🎓 Learning Outcomes

### What This Project Demonstrates

#### C++ Concepts

1. **OOP Fundamentals**
   - Encapsulation
   - Inheritance
   - Polymorphism
   - Abstraction

2. **Advanced Features**
   - Virtual functions
   - Pure virtual functions (interfaces)
   - Abstract classes
   - Virtual destructors

3. **Design Patterns**
   - Prototype Pattern (`clone()`)
   - Factory Pattern (`MateriaSource`)
   - Strategy Pattern (AI decisions)

4. **Memory Management**
   - Dynamic allocation (`new` / `delete`)
   - Deep copy vs Shallow copy
   - Copy constructors
   - Assignment operators
   - Destructors
   - Ownership semantics

5. **Best Practices**
   - Orthodox Canonical Form
   - RAII (Resource Acquisition Is Initialization)
   - DRY (Don't Repeat Yourself)
   - Single Responsibility Principle

#### Software Engineering

1. **Project Organization**
   - Modular structure
   - Separation of concerns
   - Header/Source organization

2. **Documentation**
   - Code comments
   - README files
   - API documentation

3. **Testing**
   - Edge case handling
   - Input validation
   - Error handling

4. **Version Control**
   - Git workflow
   - Meaningful commits
   - Branch management

---

## 🐛 Known Issues

### Current Limitations

1. **No Persistent Storage**
   - Progress is not saved between sessions
   - Future: Implement save/load system

2. **Console-Only UI**
   - Text-based interface
   - Future: GUI version with SDL/SFML

3. **Single Player Only**
   - No multiplayer support
   - Future: Network play

4. **Limited AI**
   - Basic decision tree
   - Future: More sophisticated AI

### Potential Improvements

- [ ] Save/Load game state
- [ ] More enemy types
- [ ] More materia types
- [ ] Skill trees
- [ ] Quest system
- [ ] Equipment system (weapons, armor)
- [ ] Multiplayer support
- [ ] GUI version
- [ ] Sound effects
- [ ] Animations

---

## 📜 License

This project is developed for educational purposes for 42 School.

```
MIT License

Copyright (c) 2025 Vlad Darius Turlas

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

---

## 👤 Author

**Vlad Darius Turlas**

- GitHub: [@vlad-darius-turlas](https://github.com/vlad-darius-turlas)
- 42 Intra: vturlas
- School: 42 School

---

## 🙏 Acknowledgments

- **42 School** for curriculum and exercises
- **C++ Community** for resources and documentation
- **Stack Overflow** for debugging help
- Everyone who tested and provided feedback

---

## 📞 Support & Contact

### Frequently Asked Questions

**Q: How do I compile the project?**  
A: Run `make` in the `ex03/` directory.

**Q: I get compilation errors. What should I do?**  
A: Check that you have g++ installed and you're in the correct directory.

**Q: The game freezes. What can I do?**  
A: Press `Ctrl+C` to exit. Please report the bug.

**Q: How do I save my progress?**  
A: Currently there is no save system. Feature in development.

**Q: Can I modify the code?**  
A: Yes! The project is open source (MIT License).

### Bug Reporting

If you find a bug:
1. Check that you're using the latest version
2. Check [Known Issues](#-known-issues)
3. Create an issue on GitHub with:
   - Bug description
   - Steps to reproduce
   - Expected vs actual output
   - Environment (OS, compiler, etc.)

---

<div align="center">

**🎮 Enjoy the game! Happy coding! 🚀**

---

Made with ❤️ and C++98

*"The best way to learn is by doing."*

---

⭐ If you found this project helpful, consider giving it a star!