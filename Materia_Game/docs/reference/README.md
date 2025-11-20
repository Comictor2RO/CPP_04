# 📚 Technical Reference Documentation - CPP_04 ex03

Welcome to the technical reference section of the project!

---

## 📋 Table of Contents

This section contains detailed documentation about all libraries, functions, and containers used in the project.

### 🔗 Available Documents:

1. **[LIBRARIES_REFERENCE.md](LIBRARIES_REFERENCE.md)**
   - All C++ standard libraries used
   - Functions from standard libraries
   - Usage examples
   - Usage statistics

2. **[FUNCTIONS_REFERENCE.md](FUNCTIONS_REFERENCE.md)**
   - All custom functions and methods
   - Complete documentation for each class
   - Parameters and return values
   - Practical examples

3. **[CONTAINERS_REFERENCE.md](CONTAINERS_REFERENCE.md)**
   - Containers and data structures used
   - Native arrays
   - Memory management with pointers
   - Best practices
   - Comparisons with STL

---

## 🎯 Quick Links

### For Beginners:

If you're new to the project, start with:
1. `LIBRARIES_REFERENCE.md` - Understand what libraries are used
2. `CONTAINERS_REFERENCE.md` - Understand how data is stored
3. `FUNCTIONS_REFERENCE.md` - Explore available functions

### For Developers:

If you want to contribute or modify the code:
1. `FUNCTIONS_REFERENCE.md` - See all available APIs
2. `CONTAINERS_REFERENCE.md` - Understand memory management
3. `LIBRARIES_REFERENCE.md` - See what standard functions you can use

### For Study:

If you want to learn from this project:
1. `CONTAINERS_REFERENCE.md` - Learn about manual memory management
2. `LIBRARIES_REFERENCE.md` - See how C++98 libraries are used
3. `FUNCTIONS_REFERENCE.md` - Study implemented design patterns

---

## 📊 Quick Overview

### Standard Libraries Used:

| Library | Purpose | Importance |
|---------|---------|------------|
| `<iostream>` | Input/Output | ⭐⭐⭐⭐⭐ |
| `<string>` | Text manipulation | ⭐⭐⭐⭐⭐ |
| `<cstdlib>` | Random, system | ⭐⭐⭐⭐ |
| `<ctime>` | Time operations | ⭐⭐ |
| `<iomanip>` | Formatting | ⭐⭐⭐ |
| `<sstream>` | String streams | ⭐⭐ |
| `<limits>` | Numeric limits | ⭐ |

### Main Classes:

| Class | File | Number of Methods |
|-------|------|-------------------|
| `Character` | `Character.hpp/cpp` | 60+ |
| `AMateria` | `AMateria.hpp/cpp` | 15+ |
| `Enemy` | `Enemy.hpp/cpp` | 20+ |
| `CombatSystem` | `CombatSystem.hpp/cpp` | 6 |
| `GameMenu` | `GameMenu.hpp/cpp` | 15+ |
| `Shop` | `Shop.hpp/cpp` | 5 |
| `Utils` | `Utils.hpp/cpp` | 8 |
| `MateriaRecipe` | `MateriaRecipe.hpp/cpp` | 5 |

### Containers Used:

| Type | Usage | Example |
|------|-------|---------|
| Native arrays | Inventory, templates | `AMateria* inventory[4]` |
| std::string | Text, names, types | `std::string name` |
| Pointers | Dynamic objects | `Character* player` |

---

## 🎓 Demonstrated Concepts

### Design Patterns:

- **Prototype Pattern** - `clone()` in AMateria
- **Factory Pattern** - `createMateria()` in MateriaSource
- **Singleton** (partial) - Static methods in Utils, CombatSystem
- **Strategy Pattern** - AI decision making in Enemy

### OOP Principles:

- **Encapsulation** - Private/Protected members
- **Inheritance** - AMateria → Ice, Cure, Fire, etc.
- **Polymorphism** - Virtual functions, override
- **Abstraction** - Pure virtual functions in ICharacter, IMateriaSource

### Memory Management:

- **Dynamic Allocation** - `new` and `delete`
- **Deep Copy** - Copy constructors
- **Ownership** - Clear responsibility
- **RAII** (partial) - Cleanup in destructors

---

## 📈 Project Statistics

### Code:
- **Total lines**: ~3500+
- **Classes**: 30+
- **Functions/Methods**: 250+
- **Source files**: 27 .cpp
- **Header files**: 27 .hpp

### Features:
- **Basic materia**: 4 (Ice, Cure, Fire, Lightning)
- **Advanced materia**: 10 (Blizzard, Inferno, etc.)
- **Crafting recipes**: 8
- **Enemy types**: 12+
- **Achievements**: 15+

---

## 🔍 How to Search for Information

### Search by Function:

```bash
# In terminal, from project directory:
grep -r "function_name" docs/reference/
```

### Search by Library:

```bash
grep -r "iostream" docs/reference/LIBRARIES_REFERENCE.md
```

### Search by Concept:

```bash
grep -r "deep copy" docs/reference/
```

---

## 💡 Reading Tips

### Symbols Used in Documentation:

- ⭐ - Importance level
- ✅ - Best practice / Correct
- ❌ - Bad practice / Wrong
- 📁 - File/Directory
- 🔧 - Function/Tool
- 📚 - Library
- 📦 - Container
- 👤 - Character-related class
- ⚔️ - Combat-related
- 🎮 - Game-related

### Code Formatting:

```cpp
// Code examples are formatted like this
int example = 42;
```

### Important Notes:

> Notes and warnings are formatted like this

---

## 🔄 Updates

### Current Version: 1.0

**Date**: November 20, 2025

**Latest Update**:
- Initial creation of reference documentation
- Complete documentation of standard libraries
- Complete documentation of custom functions
- Complete documentation of containers and structures

### Future Plans:

- [ ] Add UML diagrams
- [ ] Add flow charts for combat
- [ ] Add more complex examples
- [ ] Video tutorials (optional)

---

## 📞 Contact and Contributions

### For Questions:

If you have questions about documentation or code:
1. Check reference documents first
2. Search the code for examples
3. Consult main README.md

### For Improvements:

If you find errors or want to improve documentation:
1. Note the error/suggestion
2. Propose a modification
3. Test that the modification is correct

---

## 🎯 Additional Resources

### Other Useful Documents:

- `../../README.md` - Project overview
- `../../STRUCTURE.md` - Project structure
- `../../REORGANIZATION_SUMMARY.md` - Reorganization details

### External C++98 Resources:

- [cppreference.com](https://en.cppreference.com/) - C++ reference
- [cplusplus.com](http://www.cplusplus.com/) - Tutorials and references
- C++98 Standard (ISO/IEC 14882:1998)

---

## 📝 License and Credits

**Project**: CPP_04 - Exercise 03  
**Author**: Vlad Darius Turlas  
**Documentation**: AI Assistant Claude  
**Standard**: C++98  
**Date**: November 2025

This project is created for educational purposes to learn advanced C++ concepts.

---

**Happy Coding! 🚀**

---
