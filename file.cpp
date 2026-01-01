#include "Brain.hpp"

Brain::Brain()
{
    std::cout << "Brain: Default constructor called" << std::endl;
}

Brain::Brain(const Brain& other)
{
    std::cout << "Brain: Copy constructor called" << std::endl;
    for (int i = 0; i < 100; i++) {
        this->ideas[i] = other.ideas[i];
    }
}

Brain& Brain::operator=(const Brain& other)
{
    std::cout << "Brain: Copy assignment operator called" << std::endl;
    if (this != &other) {
        for (int i = 0; i < 100; i++) {
            this->ideas[i] = other.ideas[i];
        }
    }
    return *this;
}

Brain::~Brain()
{
    std::cout << "Brain: Destructor called" << std::endl;
}

void Brain::setIdea(int index, const std::string& idea)
{
    if (index >= 0 && index < 100) {
        this->ideas[index] = idea;
    }
}

std::string Brain::getIdea(int index) const
{
    if (index >= 0 && index < 100) {
        return this->ideas[index];
    }
    return "";
}





#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"

int main() {
    std::cout << "####### Correct polymorphism #######" << std::endl;
    const Animal* meta = new Animal();
    const Animal* j = new Dog();
    const Animal* i = new Cat();
    
    std::cout << j->getType() << " " << std::endl;
    std::cout << i->getType() << " " << std::endl;
    i->makeSound();
    j->makeSound();
    meta->makeSound();
    
    delete meta;
    delete j;
    delete i;
    
    std::cout <<  std::endl <<"####### Wrong polymorphism #######" << std::endl;
    const WrongAnimal* wrongMeta = new WrongAnimal();
    const WrongAnimal* wrongCat = new WrongCat();
    
    std::cout << wrongCat->getType() << " " << std::endl;
    wrongCat->makeSound();  // here's the problem
    wrongMeta->makeSound();
    
    delete wrongMeta;
    delete wrongCat;
    
    std::cout <<  std::endl <<"####### Brain tests #######" << std::endl;
    
    // Basic leak test
    const Animal* dog = new Dog();
    const Animal* cat = new Cat();
    delete dog;
    delete cat;
    
    std::cout << std::endl << "--- Array test ---" << std::endl;
    Animal* animals[4];
    animals[0] = new Dog();
    animals[1] = new Dog();
    animals[2] = new Cat();
    animals[3] = new Cat();
    
    for (int idx = 0; idx < 4; idx++) {
        delete animals[idx];
    }
    
    std::cout << std::endl << "--- Deep copy test ---" << std::endl;
    Dog dog1;
    dog1.getBrain()->setIdea(0, "Chase cats");
    
    Dog dog2(dog1);
    std::cout << "Dog1 idea: " << dog1.getBrain()->getIdea(0) << std::endl;
    std::cout << "Dog2 idea: " << dog2.getBrain()->getIdea(0) << std::endl;
    
    dog2.getBrain()->setIdea(0, "Play fetch");
    std::cout << "After modifying dog2:" << std::endl;
    std::cout << "Dog1 idea: " << dog1.getBrain()->getIdea(0) << std::endl;
    std::cout << "Dog2 idea: " << dog2.getBrain()->getIdea(0) << std::endl;
    
    return 0;
}






#include <iostream>
#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"

int main() {
    std::cout << "=== Basic test ===" << std::endl;
    const Animal* j = new Dog();
    const Animal* i = new Cat();
    
    delete j; // Should not create a leak
    delete i;
    
    std::cout << "\n=== Array test (half Dog, half Cat) ===" << std::endl;
    const int size = 6;
    Animal* animals[size];
    
    // Fill half with Dogs
    for (int idx = 0; idx < size / 2; idx++) {
        animals[idx] = new Dog();
    }
    
    // Fill half with Cats
    for (int idx = size / 2; idx < size; idx++) {
        animals[idx] = new Cat();
    }
    
    std::cout << "\n--- Making sounds ---" << std::endl;
    for (int idx = 0; idx < size; idx++) {
        std::cout << animals[idx]->getType() << ": ";
        animals[idx]->makeSound();
    }
    
    std::cout << "\n--- Deleting all animals ---" << std::endl;
    for (int idx = 0; idx < size; idx++) {
        delete animals[idx];
    }
    
    std::cout << "\n=== Deep copy test for Dog ===" << std::endl;
    Dog* dog1 = new Dog();
    dog1->getBrain()->setIdea(0, "I want to chase cats");
    dog1->getBrain()->setIdea(1, "I love bones");
    
    std::cout << "\n--- Creating dog2 as copy of dog1 ---" << std::endl;
    Dog* dog2 = new Dog(*dog1);
    
    std::cout << "\n--- Original dog1 ideas ---" << std::endl;
    std::cout << "Idea 0: " << dog1->getBrain()->getIdea(0) << std::endl;
    std::cout << "Idea 1: " << dog1->getBrain()->getIdea(1) << std::endl;
    
    std::cout << "\n--- Copied dog2 ideas (should be same) ---" << std::endl;
    std::cout << "Idea 0: " << dog2->getBrain()->getIdea(0) << std::endl;
    std::cout << "Idea 1: " << dog2->getBrain()->getIdea(1) << std::endl;
    
    std::cout << "\n--- Modifying dog2's brain ---" << std::endl;
    dog2->getBrain()->setIdea(0, "I want to play fetch");
    
    std::cout << "\n--- dog1 ideas (should be unchanged - deep copy) ---" << std::endl;
    std::cout << "Idea 0: " << dog1->getBrain()->getIdea(0) << std::endl;
    
    std::cout << "\n--- dog2 ideas (should be modified) ---" << std::endl;
    std::cout << "Idea 0: " << dog2->getBrain()->getIdea(0) << std::endl;
    
    std::cout << "\n--- Brain addresses (should be different) ---" << std::endl;
    std::cout << "dog1 brain address: " << dog1->getBrain() << std::endl;
    std::cout << "dog2 brain address: " << dog2->getBrain() << std::endl;
    
    delete dog1;
    delete dog2;
    
    std::cout << "\n=== Deep copy test for Cat ===" << std::endl;
    Cat cat1;
    cat1.getBrain()->setIdea(0, "I want to sleep");
    cat1.getBrain()->setIdea(1, "I need food");
    
    std::cout << "\n--- Testing assignment operator ---" << std::endl;
    Cat cat2;
    cat2 = cat1;
    
    std::cout << "\n--- cat1 ideas ---" << std::endl;
    std::cout << "Idea 0: " << cat1.getBrain()->getIdea(0) << std::endl;
    
    std::cout << "\n--- cat2 ideas (should be same) ---" << std::endl;
    std::cout << "Idea 0: " << cat2.getBrain()->getIdea(0) << std::endl;
    
    std::cout << "\n--- Modifying cat2's brain ---" << std::endl;
    cat2.getBrain()->setIdea(0, "I hate dogs");
    
    std::cout << "\n--- cat1 ideas (should be unchanged - deep copy) ---" << std::endl;
    std::cout << "Idea 0: " << cat1.getBrain()->getIdea(0) << std::endl;
    
    std::cout << "\n--- cat2 ideas (should be modified) ---" << std::endl;
    std::cout << "Idea 0: " << cat2.getBrain()->getIdea(0) << std::endl;
    
    std::cout << "\n--- Brain addresses (should be different) ---" << std::endl;
    std::cout << "cat1 brain address: " << cat1.getBrain() << std::endl;
    std::cout << "cat2 brain address: " << cat2.getBrain() << std::endl;
    
    std::cout << "\n=== End of program ===" << std::endl;
    
    return 0;
}