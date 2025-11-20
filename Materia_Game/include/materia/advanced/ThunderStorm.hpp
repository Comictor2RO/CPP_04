#ifndef THUNDERSTORM_HPP
#define THUNDERSTORM_HPP

#include "AMateria.hpp"

class ThunderStorm : public AMateria
{
public:
    ThunderStorm();
    ThunderStorm(const ThunderStorm &other);
    ThunderStorm &operator=(const ThunderStorm &other);
    ~ThunderStorm();

    AMateria *clone() const;
    void use(ICharacter &target);

    // Metode pentru combat
    int calculateEffect(Character* user, Character* target) const;
    void applyEffect(Character* target) const;
    std::string getDescription() const;
};

#endif


