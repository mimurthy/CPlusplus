#include "my_unique_ptr.hpp"
#include "my_shared_ptr.hpp"
#include "my_weak_ptr.hpp"
#include <iostream>

using namespace mine;

class Base 
{
    int x;
    int y;
public:
    Base(int x, float y) : x(x), y(y) {
        std::cout << "Constructor " << std::endl;
    }
  
    void func() {
        std::cout << x << ", " << y << std::endl;
    }
};

class Derived : public Base {};

int main() {
    
    auto sp1 = make_shared<Base>(10, 20);

    //shared_ptr<Base> sp2(new Base(20,30));    
    sp1->func();
    return 0;
}
