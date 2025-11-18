#include "Animal.hpp"
#include "Cat.hpp"
#include "Dog.hpp"

int main()
{
    std::cout << "=== Creating array of Animals (Dogs then Cats) ===\n";
    const int N = 6;
    Animal *arr[N];
    for (int i = 0; i < N / 2; ++i) {
        Dog *dog = new Dog();
        dog->setIdea(0, "I want bones");
        arr[i] = dog;
    }
    for (int i = N / 2; i < N; ++i) {
        Cat *cat = new Cat();
        cat->setIdea(0, "I want milk");
        arr[i] = cat;
    }

    std::cout << "\n=== Types and first idea ===\n";
    for (int i = 0; i < N; ++i) {
        std::cout << arr[i]->getType() << " - ";
        if (arr[i]->getType() == "Dog")
            std::cout << static_cast<Dog*>(arr[i])->getIdea(0) << '\n';
        else
            std::cout << static_cast<Cat*>(arr[i])->getIdea(0) << '\n';
    }

    std::cout << "\n=== Deep copy test ===\n";
    Dog *orig = new Dog();
    orig->setIdea(0, "Original dog idea");
    Dog copy(*orig);
    copy.setIdea(0, "Copy dog idea");
    std::cout << "orig idea: " << orig->getIdea(0) << '\n';
    std::cout << "copy idea: " << copy.getIdea(0) << '\n';

    std::cout << "\n=== Deleting array ===\n";
    for (int i = 0; i < N; ++i)
        delete arr[i];

    delete orig;

    std::cout << "Done.\n";
    return 0;
}