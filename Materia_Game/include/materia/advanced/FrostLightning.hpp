#ifndef FROSTLIGHTNING_HPP
#define FROSTLIGHTNING_HPP

#include "AMateria.hpp"

class FrostLightning : public AMateria
{
public:
    FrostLightning();
    FrostLightning(const FrostLightning &other);
    FrostLightning &operator=(const FrostLightning &other);
    ~FrostLightning();

    AMateria *clone() const;
    void use(ICharacter &target);

    // Metode pentru combat
    int calculateEffect(Character* user, Character* target) const;
    void applyEffect(Character* target) const;
    std::string getDescription() const;
};

#endif


