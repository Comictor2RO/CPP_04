#ifndef SHIELD_HPP
#define SHIELD_HPP

#include "AMateria.hpp"

class Shield : public AMateria
{
public:
    Shield();
    Shield(const Shield &other);
    Shield &operator=(const Shield &other);
    ~Shield();

    AMateria *clone() const;
    void use(ICharacter &target);

    // Metode pentru combat
    int calculateEffect(Character* user, Character* target) const;
    void applyEffect(Character* target) const;
    std::string getDescription() const;
};

#endif


