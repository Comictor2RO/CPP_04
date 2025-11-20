#ifndef BLIZZARD_HPP
#define BLIZZARD_HPP

#include "AMateria.hpp"

class Blizzard : public AMateria
{
public:
    Blizzard();
    Blizzard(const Blizzard &other);
    Blizzard &operator=(const Blizzard &other);
    ~Blizzard();

    AMateria *clone() const;
    void use(ICharacter &target);

    // Metode pentru combat
    int calculateEffect(Character* user, Character* target) const;
    void applyEffect(Character* target) const;
    std::string getDescription() const;
};

#endif


