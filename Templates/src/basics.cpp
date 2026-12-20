// Template basics: primary, explicit/partial specialization, variadic templates, parameter packs

#include <iostream>

using namespace std;

// ---- Product of non-type template args: recursive version (C++11 style) ----
template<size_t... args>
struct Product;

template<size_t Head, size_t... Tail>
struct Product<Head, Tail...> {
    constexpr static size_t value = Head * Product<Tail...>::value;
};

template<>
struct Product<> {
    constexpr static size_t value = 1;
};

// ---- Sum: fold expression version (C++17) ----
template<size_t... args>
struct Sum {
    static constexpr size_t value = (args + ... + 0);
};

// ---- Factorial<N>: recursive class template (C++11 style) ----
template<size_t N>
struct Factorial {
    constexpr static size_t value = N * Factorial<N-1>::value;
};

template<>
struct Factorial<0> {
    constexpr static size_t value = 1;
};

int main() 
{
    static_assert(Product<1,2,3,4>::value == 24);
    static_assert(Sum<1,2,4,5,20>::value == 32);
    static_assert(Factorial<5>::value == 120);    
}
