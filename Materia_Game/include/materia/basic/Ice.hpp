#ifndef ICE_HPP
#define ICE_HPP

#include "AMateria.hpp"

class Ice : public AMateria
{
public:
    Ice();
    Ice(const Ice &other);
    Ice &operator=(const Ice &other);
    ~Ice();

    AMateria *clone() const;
    void use(ICharacter &target);

    // Metode noi pentru combat
    int calculateEffect(Character* user, Character* target) const;
    void applyEffect(Character* target) const;
    std::string getDescription() const;
};

#endif
