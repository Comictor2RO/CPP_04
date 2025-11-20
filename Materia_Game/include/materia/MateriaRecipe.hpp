#ifndef MATERIARECIPE_HPP
#define MATERIARECIPE_HPP

#include "AMateria.hpp"
#include <string>

class MateriaRecipe
{
private:
    struct Recipe
    {
        std::string ingredient1;
        std::string ingredient2;
        std::string result;
        std::string description;
    };
    
    Recipe* recipes;
    int recipeCount;

public:
    MateriaRecipe();
    ~MateriaRecipe();

    void displayRecipes() const;
    AMateria* craft(AMateria* m1, AMateria* m2);
    bool canCraft(std::string const &type1, std::string const &type2) const;
    std::string getResultType(std::string const &type1, std::string const &type2) const;
};

#endif


