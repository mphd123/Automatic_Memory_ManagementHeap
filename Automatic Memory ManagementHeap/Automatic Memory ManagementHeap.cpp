
#include <iostream>
#include <ostream>

#include "Heap.h"
void a();
void b();
int main(int argc, char* argv[])
{
        Heap* heap = new Heap();
        heap->printBlocks();
        //a();
        b();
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
     Typedesc* td = new Typedesc("car",sizeof(Car),offsetsCar);
     Heap* heap = new Heap();
     heap->registerType(td->name,td);
     void* mem = heap->alloc(td->name);
        
     // this waywithout the constructor in typedisc still thinking what is better
     Car* car = new (mem) Car;

     std::cout<<car->price<< car->name<<std::endl;
     
     void* mem2 = heap->alloc("car");
     Car* car2 = new (mem) Car;
     
        
        
     heap->printBlocks();
}
class Person
 {
 public:
     int id = 0;
     Person* knownPerson = nullptr;
 };
void b()
 {
        std::cout<<"Object with pointer example"<< std::endl;
        std::vector<size_t> offsetsPerson{offsetof(Person,knownPerson)};

        Typedesc* td = new Typedesc("p", sizeof(Person),offsetsPerson);
       
       Heap* heap = new Heap();
       heap->registerType(td->name,td);
       void* mem = heap->alloc(td->name);
       Person* p1 = new (mem) Person;
       void* mem2 = heap->alloc(td->name);
       Person* p2 = new (mem2) Person;
       p1->knownPerson = p2;
       p2->id = 1;
       std::cout<<"b() initial blocks created"<< std::endl;
       heap->printBlocks();
       std::cout<<"p1 id="<<  p1->id << " next id "<<  p1->knownPerson->id <<std::endl;
       std::cout<<"p2 id="<<  p2->id <<" next known Person pointer "<<p2->knownPerson <<std::endl;
       std::cout<<"dump"<< std::endl;
       heap->dump();
 
 
 }
