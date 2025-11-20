# 📚 Complete Reference - C++ Libraries and Functions

**Project**: CPP_04 - Exercise 03
**Standard**: C++98
**Date**: November 20, 2025

---

## 📋 Table of Contents

1. [Standard Libraries Used](#standard-libraries-used)
2. [Functions from Standard Libraries](#functions-from-standard-libraries)
3. [STL Containers](#stl-containers)
4. [Data Types](#data-types)
5. [Operators and Manipulators](#operators-and-manipulators)
6. [Usage Examples](#usage-examples)

---

## 📚 Standard Libraries Used

### 1. `<iostream>` - Input/Output Stream
**Location**: Used in almost all files
**Purpose**: Input/output operations (console)

#### Objects used:
```cpp
std::cout     // Output stream (display to console)
std::cin      // Input stream (read from keyboard)
std::cerr     // Error stream (display errors)
std::endl     // End line (new line + flush buffer)
```

#### Usage examples:
```cpp
std::cout << "Hello World!" << std::endl;
std::cin >> playerName;
```

#### Files where it's used:
- `src/core/AMateria.cpp`
- `src/core/Character.cpp`
- `src/game/GameMenu.cpp`
- `src/combat/CombatSystem.cpp`
- `src/game/Shop.cpp`
- `src/game/Achievement.cpp`
- `src/combat/Enemy.cpp`
- `src/combat/Boss.cpp`
- `src/utils/Utils.cpp`

---

### 2. `<string>` - String Handling
**Location**: Used in most headers
**Purpose**: String manipulation

#### Main class:
```cpp
std::string   // Class for character strings
```

#### std::string methods used:
```cpp
.length()          // Returns string length
.c_str()           // Converts to C-string (char*)
.substr()          // Extracts substring
.find()            // Searches for substring
.append()          // Appends to end
operator+          // Concatenation
operator+=         // Concatenation and assignment
operator==         // Comparison
```

#### Usage examples:
```cpp
std::string name = "Player";
std::string type = "ice";
std::string fullName = name + " the Warrior";
```

#### Files where it's used:
- `include/core/AMateria.hpp`
- `include/core/ICharacter.hpp`
- `include/core/IMateriaSource.hpp`
- `include/game/Achievement.hpp`
- `include/combat/Enemy.hpp`
- `include/game/Shop.hpp`
- `include/utils/Utils.hpp`
- `include/materia/MateriaRecipe.hpp`

---

### 3. `<cstdlib>` - C Standard Library
**Location**: Used for utility functions
**Purpose**: Basic C functions (random, conversions, system)

#### Functions used:
```cpp
rand()        // Generates random number
srand()       // Initializes random generator
exit()        // Terminates program
system()      // Executes system command
```

#### Usage examples:
```cpp
int random = rand() % 100;           // Random number 0-99
srand(time(0));                      // Seed random with current time
system("clear");                     // Clear screen (Linux)
```

#### Files where it's used:
- `src/materia/basic/Ice.cpp`
- `src/materia/basic/Cure.cpp`
- `src/materia/basic/Fire.cpp`
- `src/materia/basic/Lightning.cpp`
- `src/materia/advanced/Poison.cpp`
- `src/materia/advanced/Blizzard.cpp`
- `src/materia/advanced/Inferno.cpp`
- `src/materia/advanced/ThunderStorm.cpp`
- `src/materia/advanced/HolyLight.cpp`
- `src/materia/advanced/ToxicCloud.cpp`
- `src/materia/advanced/Plague.cpp`
- `src/materia/advanced/FrostLightning.cpp`
- `src/materia/advanced/MagmaBurst.cpp`
- `src/core/Character.cpp`
- `src/combat/Enemy.cpp`
- `src/combat/CombatSystem.cpp`
- `src/game/GameMenu.cpp`
- `src/utils/Utils.cpp`

---

### 4. `<ctime>` - Time Library
**Location**: Used for time-related operations
**Purpose**: Seed for random, time measurement

#### Functions used:
```cpp
time()        // Returns current time (epoch seconds)
```

#### Usage examples:
```cpp
srand(time(0));    // Seed for random with current time
```

#### Files where it's used:
- `src/materia/basic/Ice.cpp`
- `src/game/GameMenu.cpp`

---

### 5. `<iomanip>` - Input/Output Manipulation
**Location**: Used for output formatting
**Purpose**: Manipulators for text formatting

#### Manipulators used:
```cpp
std::setw(n)       // Sets width for next output
std::left          // Left align
std::right         // Right align
std::setprecision  // Sets precision for floating point numbers
```

#### Usage examples:
```cpp
std::cout << std::setw(20) << std::left << name << std::endl;
// Output: "Player              " (20 characters, left aligned)
```

#### Files where it's used:
- `include/core/Character.hpp`
- `src/core/Character.cpp`
- `src/game/Achievement.cpp`

---

### 6. `<sstream>` - String Stream
**Location**: Used for string stream manipulation
**Purpose**: Conversions and complex string construction

#### Classes used:
```cpp
std::stringstream    // Stream for strings
std::ostringstream   // Output string stream
std::istringstream   // Input string stream
```

#### Usage examples:
```cpp
std::stringstream ss;
ss << "Level: " << level << ", XP: " << xp;
std::string result = ss.str();
```

#### Files where it's used:
- `src/core/AMateria.cpp`
- `src/core/Character.cpp`

---

### 7. `<limits>` - Numeric Limits
**Location**: Used for data type limits
**Purpose**: Min/max values for numeric types

#### Functions used:
```cpp
std::numeric_limits<int>::max()     // Maximum value for int
std::numeric_limits<int>::min()     // Minimum value for int
```

#### Usage examples:
```cpp
int maxInt = std::numeric_limits<int>::max();
```

#### Files where it's used:
- `src/utils/Utils.cpp`

---

## 🔧 Functions from Standard Libraries

### I/O Functions (iostream)

| Function | Description | Usage Examples |
|----------|-------------|----------------|
| `std::cout <<` | Display to console | `std::cout << "HP: " << hp;` |
| `std::cin >>` | Read from keyboard | `std::cin >> choice;` |
| `std::endl` | New line + flush buffer | `std::cout << "Done!" << std::endl;` |
| `.ignore()` | Ignore characters from buffer | `std::cin.ignore(1000, '\n');` |
| `.clear()` | Clear error flags | `std::cin.clear();` |

### String Functions (string)

| Method | Description | Usage Examples |
|--------|-------------|----------------|
| `.length()` | String length | `if (name.length() > 10)` |
| `.c_str()` | Convert to C-string | `printf("%s", name.c_str());` |
| `.empty()` | Check if empty | `if (type.empty())` |
| `operator+` | Concatenation | `fullName = firstName + lastName;` |
| `operator==` | Comparison | `if (type == "ice")` |

### Random Functions (cstdlib + ctime)

| Function | Description | Usage Examples |
|----------|-------------|----------------|
| `srand(seed)` | Initialize RNG | `srand(time(0));` |
| `rand()` | Random number | `int n = rand() % 100;` |
| `time(0)` | Current time | `srand(time(0));` |

### System Functions (cstdlib)

| Function | Description | Usage Examples |
|----------|-------------|----------------|
| `system(cmd)` | Execute system command | `system("clear");` |
| `exit(code)` | Terminate program | `exit(0);` |

---

## 📦 STL Containers

### ⚠️ Important Note
This project **DOES NOT** use complex STL containers (vector, map, list, etc.) to comply with exercise requirements and to demonstrate manual memory management.

### "Simple" Containers Used:

#### 1. **std::string**
Technically an STL container, but allowed and recommended in C++98.

**Usage**:
- Storing character names
- Storing materia types
- Storing messages and descriptions

**Examples**:
```cpp
std::string name;                    // Character name
std::string type = "ice";            // Materia type
std::string description = "...";     // Description
```

#### 2. **Native C++ Arrays**
Used for fixed storage (complying with requirements).

**Usage**:
```cpp
AMateria* inventory[4];              // Character inventory (max 4 materia)
AMateria* materias[4];               // MateriaSource (max 4 templates)
std::string types[] = {"ice", "fire"};  // Temporary arrays
```

---

## 🎯 Data Types

### Fundamental Types Used

| Type | Usage | Examples |
|------|-------|----------|
| `int` | Stats, counters, indices | `int hp, mp, level, gold` |
| `bool` | Flags, states | `bool isAlive, hasEffect` |
| `char` | Characters (rarely used directly) | - |
| `float/double` | (Not used in this project) | - |

### Custom Types (Classes)

| Class | Purpose | File |
|-------|---------|------|
| `AMateria` | Abstract class for materia | `include/core/AMateria.hpp` |
| `ICharacter` | Interface for characters | `include/core/ICharacter.hpp` |
| `Character` | Player/enemy character | `include/core/Character.hpp` |
| `IMateriaSource` | Interface for materia sources | `include/core/IMateriaSource.hpp` |
| `MateriaSource` | Materia source | `include/core/MateriaSource.hpp` |
| `Enemy` | Enemy | `include/combat/Enemy.hpp` |
| `Boss` | Boss | `include/combat/Boss.hpp` |
| `Shop` | Shop | `include/game/Shop.hpp` |
| `Achievement` | Achievements | `include/game/Achievement.hpp` |
| ... | ... | ... |

---

## 🎨 Operators and Manipulators

### Overloaded Operators Used

#### 1. **Assignment Operator (`operator=`)**
```cpp
Character& operator=(const Character& other);
AMateria& operator=(const AMateria& other);
```

**Purpose**: Deep copy for complex objects

#### 2. **Comparison Operators**
```cpp
if (type == "ice")              // String comparison
if (hp > 0)                     // Numeric comparison
```

#### 3. **Arithmetic Operators**
```cpp
hp += healing;                  // Addition and assignment
damage *= 2;                    // Multiplication and assignment
gold -= cost;                   // Subtraction and assignment
```

### I/O Manipulators

| Manipulator | Purpose | Example |
|-------------|---------|---------|
| `std::endl` | New line + flush | `std::cout << "Done" << std::endl;` |
| `std::setw(n)` | Set width | `std::cout << std::setw(20) << name;` |
| `std::left` | Left align | `std::cout << std::left << name;` |
| `std::right` | Right align | `std::cout << std::right << value;` |

---

## 💡 Usage Examples

### Example 1: Input Reading with Validation
```cpp
// From Utils.cpp
int choice;
while (!(std::cin >> choice))
{
    std::cin.clear();                                    // Clear error flags
    std::cin.ignore(std::numeric_limits<int>::max(), '\n');  // Ignore invalid input
    std::cout << "Invalid input! Try again: ";
}
```

### Example 2: Output Formatting with setw
```cpp
// From Character.cpp
std::cout << "║ 👤 Name:     " 
          << std::setw(20) << std::left << name 
          << "║" << std::endl;
// Output: "║ 👤 Name:     Player              ║"
```

### Example 3: Complex String Construction with stringstream
```cpp
// From Character.cpp
std::stringstream xpDisplay;
xpDisplay << experience << "/" << getXPNeeded();
std::cout << "║ 📈 Experience: " 
          << std::setw(18) << std::left << xpDisplay.str() 
          << "║" << std::endl;
// Output: "║ 📈 Experience: 150/200          ║"
```

### Example 4: Random Number Generation
```cpp
// From Ice.cpp
srand(time(0));                    // Seed (done once at start)
int chance = rand() % 100;          // 0-99
if (chance < 20)                    // 20% chance
    applyFreezeEffect(target);
```

### Example 5: String Manipulation
```cpp
std::string fullName = firstName + " " + lastName;   // Concatenation
if (type == "ice" || type == "blizzard")             // Comparison
    std::cout << "❄️ Cold damage!";
    
std::string desc = "Type: " + type;                  // Construction
desc += " | Power: ";                                 // Addition
```

### Example 6: Arrays and Pointers
```cpp
// From Character.cpp
AMateria* inventory[4];              // Array of pointers

// Initialization
for (int i = 0; i < 4; ++i)
    inventory[i] = NULL;

// Equipping
void equip(AMateria* m)
{
    for (int i = 0; i < 4; ++i)
    {
        if (inventory[i] == NULL)
        {
            inventory[i] = m;
            break;
        }
    }
}

// Cleanup
for (int i = 0; i < 4; ++i)
{
    if (inventory[i] != NULL)
    {
        delete inventory[i];
        inventory[i] = NULL;
    }
}
```

---

## 📊 Usage Statistics

### Top Libraries Used

| Library | Number of Files | Importance |
|---------|-----------------|------------|
| `<iostream>` | 20+ | ⭐⭐⭐⭐⭐ |
| `<string>` | 25+ | ⭐⭐⭐⭐⭐ |
| `<cstdlib>` | 18+ | ⭐⭐⭐⭐ |
| `<ctime>` | 2 | ⭐⭐ |
| `<iomanip>` | 3 | ⭐⭐⭐ |
| `<sstream>` | 2 | ⭐⭐ |
| `<limits>` | 1 | ⭐ |

### Most Used Functions

1. **std::cout** - Output (used 500+ times)
2. **std::string** - Text manipulation (200+ instances)
3. **rand()** - Random generation (50+ uses)
4. **std::cin** - Input (30+ uses)
5. **std::setw()** - Formatting (40+ uses)

---

## 🎓 Observed Best Practices

### ✅ What the Project Does Well

1. **Avoids complex STL containers** - Complies with C++98 basic requirements
2. **Uses pointers manually** - Demonstrates memory management
3. **Input validation** - All inputs are validated
4. **Consistent formatting** - Uses setw() for nice output
5. **Correct random seeding** - srand(time(0)) at initialization
6. **Memory cleanup** - Correct deletes in destructors

### 🔒 Memory Management

```cpp
// ALLOCATION
AMateria* materia = new Ice();

// USAGE
materia->use(target);

// DEALLOCATION
delete materia;
materia = NULL;    // Good practice
```

---

## 📝 Conclusion

This project demonstrates correct use of C++98 standard libraries for:
- ✅ Formatted Input/Output
- ✅ String manipulation
- ✅ Random number generation
- ✅ Manual memory management
- ✅ Professional output formatting

**All libraries are standard C++98** and require no external linking.

---
