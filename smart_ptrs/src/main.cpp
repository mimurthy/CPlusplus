#include "my_unique_ptr.hpp"
#include "my_shared_ptr.hpp"
#include "my_weak_ptr.hpp"
#include <iostream>

using namespace mine;

class Base {};

class Derived : public Base {};
//class Derived {};

int main() {
    shared_ptr<Derived> sp2;
    shared_ptr<Base> sp1 = sp2;
    return 0;
}
