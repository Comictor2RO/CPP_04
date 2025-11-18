#ifndef __DOG_HPP__
#define __DOG_HPP__
#include "Animal.hpp"
#include "Brain.hpp"

class Dog : public Animal{
    public:
        Dog();
        Dog(const std::string &type);
        Dog(const Dog &other);
        Dog &operator=(const Dog &other);

        void makeSound() const;
        void setIdea(int idx, const std::string &idea);
        std::string getIdea(int idx) const;

        ~Dog();
    private:
        Brain *brain;
};


#endif // __DOG_HPP__
