#ifndef PLAGUE_HPP
#define PLAGUE_HPP

#include "AMateria.hpp"

class Plague : public AMateria
{
public:
    Plague();
    Plague(const Plague &other);
    Plague &operator=(const Plague &other);
    ~Plague();

    AMateria *clone() const;
    void use(ICharacter &target);

    // Metode pentru combat
    int calculateEffect(Character* user, Character* target) const;
    void applyEffect(Character* target) const;
    std::string getDescription() const;
};

#endif


