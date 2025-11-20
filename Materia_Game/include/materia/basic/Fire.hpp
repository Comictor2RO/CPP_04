#ifndef FIRE_HPP
#define FIRE_HPP

#include "AMateria.hpp"

class Fire : public AMateria
{
public:
    Fire();
    Fire(const Fire &other);
    Fire &operator=(const Fire &other);
    ~Fire();

    AMateria *clone() const;
    void use(ICharacter &target);

    // Metode pentru combat
    int calculateEffect(Character* user, Character* target) const;
    void applyEffect(Character* target) const;
    std::string getDescription() const;
};

#endif


