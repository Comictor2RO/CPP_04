#ifndef TOXICCLOUD_HPP
#define TOXICCLOUD_HPP

#include "AMateria.hpp"

class ToxicCloud : public AMateria
{
public:
    ToxicCloud();
    ToxicCloud(const ToxicCloud &other);
    ToxicCloud &operator=(const ToxicCloud &other);
    ~ToxicCloud();

    AMateria *clone() const;
    void use(ICharacter &target);

    // Metode pentru combat
    int calculateEffect(Character* user, Character* target) const;
    void applyEffect(Character* target) const;
    std::string getDescription() const;
};

#endif


