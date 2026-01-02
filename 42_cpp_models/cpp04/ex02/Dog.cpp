#include "Dog.hpp"

Dog::Dog() : Animal()
{
    this->type = "Dog";
    this->brain = new Brain();
    std::cout << "Dog: Default constructor called" << std::endl;
}

Dog::Dog(const Dog& other) : Animal(other)
{
    std::cout << "Dog: Copy constructor called" << std::endl;
    this->brain = new Brain(*other.brain);
}

Dog& Dog::operator=(const Dog& other)
{
    std::cout << "Dog: Copy assignment operator called" << std::endl;
    if (this != &other) {
        Animal::operator=(other);
        delete this->brain; // DELETE old Brain first!
        this->brain = new Brain(*other.brain);  // then allocate new one
    }
    return *this;
}

Dog::~Dog()
{
    delete this->brain;
    std::cout << "Dog: Destructor called" << std::endl;
}

void Dog::makeSound() const
{
    std::cout << "Dog: Woof   Woof" << std::endl;
}

Brain* Dog::getBrain() const {
    return this->brain;
}