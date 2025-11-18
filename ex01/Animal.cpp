#include "Animal.hpp"

Animal::Animal(): type("Animal")
{
    std::cout << "Default constructor\n";
}

Animal::Animal(const std::string &type): type(type)
{
    std::cout << "1-param constructor\n";
}

Animal::Animal(const Animal &other): type(other.type)
{
    std::cout << "Copy constructor\n";
}
Animal &Animal::operator=(const Animal &other)
{
    if(this == &other)
        return *this;
    type = other.type;
    std::cout << "Assignment operator=\n";
    return *this;
}

void Animal::makeSound() const
{
    std::cout << "Animal " << type << " makes a sound\n";
}

std::string Animal::getType() const
{
    return type;
}

Animal::~Animal()
{
    std::cout << "Animal " << type << " destructed\n";
}