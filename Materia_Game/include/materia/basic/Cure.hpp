#ifndef CURE_HPP
#define CURE_HPP

#include "AMateria.hpp"

class Cure : public AMateria
{
public:
    Cure();
    Cure(const Cure &other);
    Cure &operator=(const Cure &other);
    ~Cure();

    AMateria *clone() const;
    void use(ICharacter &target);

    // Metode noi pentru combat
    int calculateEffect(Character* user, Character* target) const;
    void applyEffect(Character* target) const;
    std::string getDescription() const;
};

#endif
