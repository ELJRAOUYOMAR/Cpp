#include "Serializer.hpp"

int main()
{
    Data data;
    data.id = 1;
    data.firstName = "Ahmed";
    data.lastName = "motawakil";

    uintptr_t raw = Serializer::serialize(&data);
    Data* res = Serializer::deserialize(raw);

    std::cout << "original data: " << &data << std::endl;
    std::cout << "deserialized data: " << res << std::endl << std::endl;
    
    std::cout << "data from the deserializer ptr" << std::endl;
    std::cout << "- id: " << res->id << std::endl;
    std::cout << "- first name: " << res->firstName << std::endl;
    std::cout << "- last name: " << res->lastName<< std::endl;


    return 0;
}