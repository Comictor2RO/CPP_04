#ifndef POISON_HPP
#define POISON_HPP

#include "AMateria.hpp"

class Poison : public AMateria
{
public:
    Poison();
    Poison(const Poison &other);
    Poison &operator=(const Poison &other);
    ~Poison();

    AMateria *clone() const;
    void use(ICharacter &target);

    // Metode pentru combat
    int calculateEffect(Character* user, Character* target) const;
    void applyEffect(Character* target) const;
    std::string getDescription() const;
};

#endif


