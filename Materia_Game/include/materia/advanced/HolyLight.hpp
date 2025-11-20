#ifndef HOLYLIGHT_HPP
#define HOLYLIGHT_HPP

#include "AMateria.hpp"

class HolyLight : public AMateria
{
public:
    HolyLight();
    HolyLight(const HolyLight &other);
    HolyLight &operator=(const HolyLight &other);
    ~HolyLight();

    AMateria *clone() const;
    void use(ICharacter &target);

    // Metode pentru combat
    int calculateEffect(Character* user, Character* target) const;
    void applyEffect(Character* target) const;
    std::string getDescription() const;
};

#endif


