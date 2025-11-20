#ifndef LIGHTNING_HPP
#define LIGHTNING_HPP

#include "AMateria.hpp"

class Lightning : public AMateria
{
public:
    Lightning();
    Lightning(const Lightning &other);
    Lightning &operator=(const Lightning &other);
    ~Lightning();

    AMateria *clone() const;
    void use(ICharacter &target);

    // Metode pentru combat
    int calculateEffect(Character* user, Character* target) const;
    void applyEffect(Character* target) const;
    std::string getDescription() const;
};

#endif


