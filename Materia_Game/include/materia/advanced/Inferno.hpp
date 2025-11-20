#ifndef INFERNO_HPP
#define INFERNO_HPP

#include "AMateria.hpp"

class Inferno : public AMateria
{
public:
    Inferno();
    Inferno(const Inferno &other);
    Inferno &operator=(const Inferno &other);
    ~Inferno();

    AMateria *clone() const;
    void use(ICharacter &target);

    // Metode pentru combat
    int calculateEffect(Character* user, Character* target) const;
    void applyEffect(Character* target) const;
    std::string getDescription() const;
};

#endif


