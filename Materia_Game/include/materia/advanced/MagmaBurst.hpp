#ifndef MAGMABURST_HPP
#define MAGMABURST_HPP

#include "AMateria.hpp"

class MagmaBurst : public AMateria
{
public:
    MagmaBurst();
    MagmaBurst(const MagmaBurst &other);
    MagmaBurst &operator=(const MagmaBurst &other);
    ~MagmaBurst();

    AMateria *clone() const;
    void use(ICharacter &target);

    // Metode pentru combat
    int calculateEffect(Character* user, Character* target) const;
    void applyEffect(Character* target) const;
    std::string getDescription() const;
};

#endif


