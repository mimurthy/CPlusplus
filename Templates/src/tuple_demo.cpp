#include <iostream>
#include <tuple>

#include "my_tuple.hpp"

int main()
{
    // Challenge 1 checks go here (construction, sizeof comparison).
    std::tuple<int, float> t1(10, 2.2);
    std::cout << std::get<1>(t1) << std::endl;

    mine::tuple<int, float> t2(10,2.2);
    std::cout << t2.val << std::endl;

    mine::tuple<int, float, double> t(1, 2.5f, 3.5);
    std::cout << mine::get<0>(t) << "\n";   // 1
    std::cout << mine::get<1>(t) << "\n";   // 2.5
    std::cout << mine::get<2>(t) << "\n";   // 3.5
    mine::get<0>(t) = 42;                   // must be writable
    std::cout << mine::get<0>(t) << "\n";   // 42

    using T3 = mine::tuple<int, float, double>;
    static_assert(std::is_same_v<mine::element<0, T3>::type, int>);
    static_assert(std::is_same_v<mine::element<1, T3>::type, float>);
    static_assert(std::is_same_v<mine::element<2, T3>::type, double>);
    static_assert(std::is_same_v<decltype(mine::get<1>(t)), float&>);
    
    return 0;
}
