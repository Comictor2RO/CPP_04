#include "MateriaRecipe.hpp"
#include "Blizzard.hpp"
#include "Inferno.hpp"
#include "ThunderStorm.hpp"
#include "ToxicCloud.hpp"
#include "HolyLight.hpp"
#include "MagmaBurst.hpp"
#include "Plague.hpp"
#include "FrostLightning.hpp"
#include <iostream>

MateriaRecipe::MateriaRecipe()
{
    // Inițializează recipes (8 rețete!)
    recipeCount = 8;
    recipes = new Recipe[recipeCount];
    
    // Recipe 1: Ice + Ice = Blizzard
    recipes[0].ingredient1 = "ice";
    recipes[0].ingredient2 = "ice";
    recipes[0].result = "blizzard";
    recipes[0].description = "Ice + Ice = Blizzard (Heavy ice + 100% freeze 2 turns)";
    
    // Recipe 2: Fire + Fire = Inferno
    recipes[1].ingredient1 = "fire";
    recipes[1].ingredient2 = "fire";
    recipes[1].result = "inferno";
    recipes[1].description = "Fire + Fire = Inferno (Extreme burn 3 turns)";
    
    // Recipe 3: Lightning + Lightning = ThunderStorm
    recipes[2].ingredient1 = "lightning";
    recipes[2].ingredient2 = "lightning";
    recipes[2].result = "thunderstorm";
    recipes[2].description = "Lightning + Lightning = ThunderStorm (100% stun 2 turns)";
    
    // Recipe 4: Poison + Poison = ToxicCloud
    recipes[3].ingredient1 = "poison";
    recipes[3].ingredient2 = "poison";
    recipes[3].result = "toxiccloud";
    recipes[3].description = "Poison + Poison = ToxicCloud (Deadly DoT 5 turns)";
    
    // Recipe 5: Cure + Cure = HolyLight
    recipes[4].ingredient1 = "cure";
    recipes[4].ingredient2 = "cure";
    recipes[4].result = "holylight";
    recipes[4].description = "Cure + Cure = HolyLight (Massive 70+ HP heal)";
    
    // Recipe 6: Fire + Ice = MagmaBurst
    recipes[5].ingredient1 = "fire";
    recipes[5].ingredient2 = "ice";
    recipes[5].result = "magmaburst";
    recipes[5].description = "Fire + Ice = MagmaBurst (Mixed element, burn/freeze)";
    
    // Recipe 7: Poison + Fire = Plague
    recipes[6].ingredient1 = "poison";
    recipes[6].ingredient2 = "fire";
    recipes[6].result = "plague";
    recipes[6].description = "Poison + Fire = Plague (Burn + Poison combo!)";
    
    // Recipe 8: Ice + Lightning = FrostLightning
    recipes[7].ingredient1 = "ice";
    recipes[7].ingredient2 = "lightning";
    recipes[7].result = "frostlightning";
    recipes[7].description = "Ice + Lightning = FrostLightning (Freeze + Stun)";
}

MateriaRecipe::~MateriaRecipe()
{
    delete[] recipes;
}

void MateriaRecipe::displayRecipes() const
{
    std::cout << "\n╔════════════════════════════════════╗" << std::endl;
    std::cout << "║      CRAFTING RECIPES              ║" << std::endl;
    std::cout << "╠════════════════════════════════════╣" << std::endl;
    
    for (int i = 0; i < recipeCount; ++i)
    {
        std::cout << "║ [" << (i+1) << "] " << recipes[i].description << std::endl;
    }
    
    std::cout << "╚════════════════════════════════════╝" << std::endl;
}

AMateria* MateriaRecipe::craft(AMateria* m1, AMateria* m2)
{
    if (!m1 || !m2)
        return NULL;
    
    std::string type1 = m1->getType();
    std::string type2 = m2->getType();
    
    // Verifică dacă recipe-ul există (în ambele ordini)
    for (int i = 0; i < recipeCount; ++i)
    {
        if ((recipes[i].ingredient1 == type1 && recipes[i].ingredient2 == type2) ||
            (recipes[i].ingredient1 == type2 && recipes[i].ingredient2 == type1))
        {
            // Recipe valid! Șterge ingredientele și returnează rezultatul
            std::cout << "✨ Crafting " << recipes[i].result << "..." << std::endl;
            
            delete m1;
            delete m2;
            
            // Creează materia rezultată bazat pe recipe
            if (recipes[i].result == "blizzard")
                return new Blizzard();
            else if (recipes[i].result == "inferno")
                return new Inferno();
            else if (recipes[i].result == "thunderstorm")
                return new ThunderStorm();
            else if (recipes[i].result == "toxiccloud")
                return new ToxicCloud();
            else if (recipes[i].result == "holylight")
                return new HolyLight();
            else if (recipes[i].result == "magmaburst")
                return new MagmaBurst();
            else if (recipes[i].result == "plague")
                return new Plague();
            else if (recipes[i].result == "frostlightning")
                return new FrostLightning();
            
            return NULL;
        }
    }
    
    // Nu există recipe
    std::cout << "❌ No recipe found for " << type1 << " + " << type2 << std::endl;
    return NULL;
}

bool MateriaRecipe::canCraft(std::string const &type1, std::string const &type2) const
{
    for (int i = 0; i < recipeCount; ++i)
    {
        if ((recipes[i].ingredient1 == type1 && recipes[i].ingredient2 == type2) ||
            (recipes[i].ingredient1 == type2 && recipes[i].ingredient2 == type1))
        {
            return true;
        }
    }
    return false;
}

std::string MateriaRecipe::getResultType(std::string const &type1, std::string const &type2) const
{
    for (int i = 0; i < recipeCount; ++i)
    {
        if ((recipes[i].ingredient1 == type1 && recipes[i].ingredient2 == type2) ||
            (recipes[i].ingredient1 == type2 && recipes[i].ingredient2 == type1))
        {
            return recipes[i].result;
        }
    }
    return "";
}

