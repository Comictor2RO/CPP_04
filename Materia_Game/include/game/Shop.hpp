#ifndef SHOP_HPP
#define SHOP_HPP

#include "AMateria.hpp"
#include "Character.hpp"
#include "IMateriaSource.hpp"
#include <string>

class Shop
{
private:
    struct ShopItem
    {
        std::string materiaType;
        int price;
        int levelRequirement;  // Level minim pentru a cumpăra
        std::string description;
    };
    
    ShopItem* inventory;
    int itemCount;
    IMateriaSource* source;

public:
    Shop(IMateriaSource* src);
    ~Shop();

    void displayShop() const;
    AMateria* buyMateria(std::string const &type, Character* buyer);
    int getPrice(std::string const &type) const;
};

#endif

