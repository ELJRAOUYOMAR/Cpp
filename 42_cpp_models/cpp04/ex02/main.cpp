#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"

int main() {
    // we can't create an object from an abstract class 
    // Animal a;
    // a.makeSound();
    std::cout <<  std::endl <<"####### Brain tests #######" << std::endl;
    const int size = 6;
    Animal* animals[size];
    
    // fill half with Dogs
    for (int i = 0; i < size / 2; i++)
        animals[i] = new Dog();
    // fill the second half with Cats
    for (int i = size / 2; i < size; i++)
        animals[i] = new Cat();
    // making sounds
    for (int i = 0; i < size; i++) {
        std::cout << animals[i]->getType() << ": ";
        animals[i]->makeSound();
        std::cout << " \n";  
    }
    // delete the animals
    for (int i = 0; i < size; i++)
        delete animals[i];
    
    std::cout << std::endl << "Deep Copy for Dogs" << std::endl;
    Dog* dog1 = new Dog();
    dog1->getBrain()->setIdea(0, " I want to eat");
    dog1->getBrain()->setIdea(1, " I want to eat a cat");

    // creating dog2 as copy of dog1
    Dog* dog2 = new Dog(*dog1);
    
    std::cout << "Original dog ideas" << std::endl;
    std::cout << "Idea 0: " << dog1->getBrain()->getIdea(0) << std::endl;
    std::cout << "Idea 1: "  << dog1->getBrain()->getIdea(0) << std::endl;

    std::cout << "copies dog2 ideas" << std::endl;
    std::cout << "Idea 0" << dog2->getBrain()->getIdea(0) << std::endl;
    std::cout << "Idea 0" << dog2->getBrain()->getIdea(0) << std::endl;
    
    std::cout << "modify ideas of dog2" << std::endl;
    dog2->getBrain()->setIdea(0, "I'm full");

    std::cout << "dog1 Idea 0: " << dog1->getBrain()->getIdea(0) << std::endl;
    std::cout << "dog2 Idea 0: " << dog2->getBrain()->getIdea(0) << std::endl;

    std::cout << "adresses of dog1 and dog2 brain" << std::endl;
    std::cout << "dog1's brain: " << dog1->getBrain() << std::endl;
    std::cout << "dog2's brain: " << dog2->getBrain() << std::endl;

    delete dog1;
    delete dog2;

    std::cout << "Deep Copy for Cats" << std::endl;
    Cat cat1;
    cat1.getBrain()->setIdea(0, "I'm hungry");
    cat1.getBrain()->setIdea(1, "there is no mouse here");
    
    Cat cat2;
    cat2 = cat1;

    std::cout << "Cat1 ideas" << std::endl;
    std::cout << "Idea 0: " << cat1.getBrain()->getIdea(0) << std::endl;

    std::cout << "Cat2 ideas" << std::endl;
    std::cout << "Idea 0: " << cat2.getBrain()->getIdea(0) << std::endl;

    std::cout << "Modifyi cat2's brain" << std::endl;
    cat2.getBrain()->setIdea(0, "I hate dogs");
    

    std::cout << "Cat1 Idea 0: " << cat1.getBrain()->getIdea(0) << std::endl;
    std::cout << "Cat2 Idea 0: " << cat2.getBrain()->getIdea(0) << std::endl;
    
    std::cout << "adresses of cat1 and cat2 brain" << std::endl;
    std::cout << "cat1's brain: " << cat1.getBrain() << std::endl;
    std::cout << "cat2's brain: " << cat2.getBrain() << std::endl;
    
    return 0;
}