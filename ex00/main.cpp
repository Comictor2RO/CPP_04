#include "Animal.hpp"
#include "Cat.hpp"
#include "Dog.hpp"

int main()
{
    std::cout << "=== Creating objects ===\n";
    Animal *a = new Animal();
    Animal *b = new Animal(*a);
    Animal *c = new Cat();
    Animal *d = new Animal;
    Animal *e = new Dog();
    *d = *c;

    std::cout << "\n=== Types ===\n";
    std::cout << a->getType() << '\n';
    std::cout << b->getType() << '\n';
    std::cout << c->getType() << '\n';
    std::cout << d->getType() << '\n';
    std::cout << e->getType() << '\n';

    std::cout << "\n=== Sounds ===\n";
    a->makeSound();
    b->makeSound();
    c->makeSound();
    d->makeSound();
    e->makeSound();

    std::cout << "\n=== Deleting ===\n";
    delete a;
    delete b;
    delete c;
    delete d;
    delete e;
    return 0;
}