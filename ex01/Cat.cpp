#include "Cat.hpp"

Cat::Cat(): Animal("Cat")
{
    std::cout << "Cat Default constructor\n";
    brain = new Brain();
}

Cat::Cat(const std::string &type): Animal(type)
{
    std::cout << "Cat 1-param constructor\n";
    brain = new Brain();
}

Cat::Cat(const Cat &other): Animal(other)
{
    std::cout << "Cat Copy constructor\n";
    brain = new Brain(*other.brain);
}

Cat &Cat::operator=(const Cat &other)
{
    if (this == &other)
        return *this;
    Animal::operator=(other);
    if (brain)
        delete brain;
    brain = new Brain(*other.brain);
    std::cout << "Cat Assignment operator=\n";
    return *this;
}

void Cat::makeSound() const
{
    std::cout << "Meow meow\n";
}

Cat::~Cat()
{
    delete brain;
    std::cout << "Cat " << getType() << " destructed\n";
}

void Cat::setIdea(int idx, const std::string &idea)
{
    if (brain)
        brain->setIdea(idx, idea);
}

std::string Cat::getIdea(int idx) const
{
    if (brain)
        return brain->getIdea(idx);
    return std::string();
}