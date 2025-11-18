#include "Dog.hpp"

Dog::Dog(): Animal("Dog")
{
    std::cout << "Dog Default constructor\n";
}
Dog::Dog(const std::string &type): Animal(type)
{
    std::cout << "Dog 1-param constructor\n";
}
Dog::Dog(const Dog &other): Animal(other)
{
    std::cout << "Dog Copy constructor\n";
}
Dog &Dog::operator=(const Dog &other)
{
    if (this == &other)
        return *this;
    Animal::operator=(other);
    std::cout << "Dog Assignment operator=\n";
    return *this;
}

void Dog::makeSound() const
{
    std::cout << "Woof woof\n";
}

Dog::~Dog()
{
    std::cout << "Dog " << getType() << " destructed\n";
}
