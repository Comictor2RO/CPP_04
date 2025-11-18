#include "Dog.hpp"

Dog::Dog(): Animal("Dog")
{
    std::cout << "Dog Default constructor\n";
    brain = new Brain();
}
Dog::Dog(const std::string &type): Animal(type)
{
    std::cout << "Dog 1-param constructor\n";
    brain = new Brain();
}
Dog::Dog(const Dog &other): Animal(other)
{
    std::cout << "Dog Copy constructor\n";
    brain = new Brain(*other.brain);
}
Dog &Dog::operator=(const Dog &other)
{
    if (this == &other)
        return *this;
    Animal::operator=(other);
    if (brain)
        delete brain;
    brain = new Brain(*other.brain);
    std::cout << "Dog Assignment operator=\n";
    return *this;
}

void Dog::makeSound() const
{
    std::cout << "Woof woof\n";
}

Dog::~Dog()
{
    delete brain;
    std::cout << "Dog " << getType() << " destructed\n";
}

void Dog::setIdea(int idx, const std::string &idea)
{
    if (brain)
        brain->setIdea(idx, idea);
}

std::string Dog::getIdea(int idx) const
{
    if (brain)
        return brain->getIdea(idx);
    return std::string();
}
