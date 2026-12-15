
#include <iostream>
#include <ostream>

#include "Heap.h"
void a();
int main(int argc, char* argv[])
{
        Heap* heap = new Heap();
        heap->printBlocks();
        a();
}

class Car
{
        public:
         int price = 4;
         std::string name = "Car";
};
 void a()
{
        std::cout<<"Car example"<< std::endl;
     
        std::vector<size_t> offsetsCar;
        Typedesc* td = new Typedesc(sizeof(Car),offsetsCar);
        Heap* heap = new Heap();
        heap->registerType("car",td);
        void* mem = heap->alloc("car");
        
        // this waywithout the constructor in typedisc still thinking what is better
        Car* car = new (mem) Car;

        std::cout<<car->price<< car->name<<std::endl;
        
        
        heap->printBlocks();
        
        
}
