#include "Shop.hpp"
#include "Difficulty.hpp"
#include "Utils.hpp"
#include <iostream>

Shop::Shop(IMateriaSource* src) : source(src)
{
    // Inițializează inventory-ul shop-ului
    itemCount = 6;
    inventory = new ShopItem[itemCount];
    
    // Ice - STARTER (FREE la început)
    inventory[0].materiaType = "ice";
    inventory[0].price = 60;
    inventory[0].levelRequirement = 1;
    inventory[0].description = "Ice bolt with freeze chance";
    
    // Fire - Level 5
    inventory[1].materiaType = "fire";
    inventory[1].price = 80;
    inventory[1].levelRequirement = 5;
    inventory[1].description = "Fireball with burn effect [Req: Lvl 5]";
    
    // Shield - Level 10
    inventory[2].materiaType = "shield";
    inventory[2].price = 90;
    inventory[2].levelRequirement = 10;
    inventory[2].description = "Protective barrier [Req: Lvl 10]";
    
    // Poison - Level 25
    inventory[3].materiaType = "poison";
    inventory[3].price = 120;
    inventory[3].levelRequirement = 25;
    inventory[3].description = "Poison DoT effect [Req: Lvl 25]";
    
    // Cure - Level 45
    inventory[4].materiaType = "cure";
    inventory[4].price = 150;
    inventory[4].levelRequirement = 45;
    inventory[4].description = "Healing spell [Req: Lvl 45]";
    
    // Lightning - Level 75
    inventory[5].materiaType = "lightning";
    inventory[5].price = 200;
    inventory[5].levelRequirement = 75;
    inventory[5].description = "Heavy lightning + stun [Req: Lvl 75]";
}

Shop::~Shop()
{
    delete[] inventory;
}

void Shop::displayShop() const
{
    Utils::displayShopHeader();
    std::cout << "╔════════════════════════════════════╗" << std::endl;
    std::cout << "║         AVAILABLE MATERIA          ║" << std::endl;
    std::cout << "╠════════════════════════════════════╣" << std::endl;
    
    for (int i = 0; i < itemCount; ++i)
    {
        std::cout << "║ [" << (i+1) << "] " << inventory[i].materiaType;
        
        // Padding pentru alignment
        int padding = 10 - inventory[i].materiaType.length();
        for (int j = 0; j < padding; ++j)
            std::cout << " ";
        
        std::cout << " - " << inventory[i].price << " gold";
        std::cout << std::endl;
        std::cout << "║     " << inventory[i].description << std::endl;
    }
    
    std::cout << "╚════════════════════════════════════╝" << std::endl;
    std::cout << "\n💡 Unlock new materia by reaching higher levels!" << std::endl;
}

AMateria* Shop::buyMateria(std::string const &type, Character* buyer)
{
    if (!buyer)
        return NULL;
    
    // Găsește item-ul în shop
    int itemIndex = -1;
    for (int i = 0; i < itemCount; ++i)
    {
        if (inventory[i].materiaType == type)
        {
            itemIndex = i;
            break;
        }
    }
    
    if (itemIndex == -1)
    {
        std::cout << "❌ Materia not found in shop!" << std::endl;
        return NULL;
    }
    
    // Verifică LEVEL REQUIREMENT (NOU!)
    if (buyer->getLevel() < inventory[itemIndex].levelRequirement)
    {
        std::cout << "❌ Level too low! " << type << " requires Level " 
                  << inventory[itemIndex].levelRequirement << std::endl;
        std::cout << "   Your level: " << buyer->getLevel() << std::endl;
        std::cout << "   🎯 Keep fighting to level up!" << std::endl;
        return NULL;
    }
    
    // Apply difficulty multiplier to price
    int basePrice = inventory[itemIndex].price;
    int price = (int)(basePrice * DifficultyManager::getShopPriceMultiplier());
    
    // Verifică dacă buyer are destui bani
    if (buyer->getGold() < price)
    {
        std::cout << "❌ Not enough gold! Need " << price << " gold." << std::endl;
        std::cout << "   You have: " << buyer->getGold() << " gold" << std::endl;
        return NULL;
    }
    
    // Creează materia
    AMateria* materia = source->createMateria(type);
    if (!materia)
    {
        std::cout << "❌ Failed to create materia!" << std::endl;
        return NULL;
    }
    
    // Scade banii
    buyer->spendGold(price);
    
    std::cout << "✓ Purchased " << type << " for " << price << " gold!" << std::endl;
    std::cout << "  Remaining gold: " << buyer->getGold() << std::endl;
    
    return materia;
}

int Shop::getPrice(std::string const &type) const
{
    for (int i = 0; i < itemCount; ++i)
    {
        if (inventory[i].materiaType == type)
            return inventory[i].price;
    }
    return -1;  // Not found
}

