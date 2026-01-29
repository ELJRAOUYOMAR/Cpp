#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"

int main() {

    Animal* dog = new Dog();

    dog->makeSound();
    // std::cout << "####### Correct polymorphism #######" << std::endl;
    // const Animal* meta = new Animal();
    // const Animal* j = new Dog();
    // const Animal* i = new Cat();
    
    // std::cout << j->getType() << " " << std::endl;
    // std::cout << i->getType() << " " << std::endl;
    // i->makeSound();
    // j->makeSound();
    // meta->makeSound();
    
    // delete meta;
    // delete j;
    // delete i;
    
    // std::cout <<  std::endl <<"####### Wrong polymorphism #######" << std::endl;
    // const WrongAnimal* wrongMeta = new WrongAnimal();
    // const WrongAnimal* wrongCat = new WrongCat();
    
    // std::cout << wrongCat->getType() << " " << std::endl;
    // wrongCat->makeSound();  // here's the problem
    // wrongMeta->makeSound();
    
    // delete wrongMeta;
    // delete wrongCat;
    
    return 0;
}