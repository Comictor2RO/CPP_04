#include "Cat.hpp"

Cat::Cat(): Animal("Cat")
{
    std::cout << "Cat Default constructor\n";
}

Cat::Cat(const std::string &type): Animal(type)
{
    std::cout << "Cat 1-param constructor\n";
}

Cat::Cat(const Cat &other): Animal(other)
{
    std::cout << "Cat Copy constructor\n";
}

Cat &Cat::operator=(const Cat &other)
{
    if (this == &other)
        return *this;
    Animal::operator=(other);
    std::cout << "Cat Assignment operator=\n";
    return *this;
}

void Cat::makeSound() const
{
    std::cout << "Meow meow\n";
}

Cat::~Cat()
{
    std::cout << "Cat " << getType() << " destructed\n";
}