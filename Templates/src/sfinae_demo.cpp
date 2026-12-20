// SFINAE

#include <iostream>
#include <type_traits>
#include <utility>
#include <vector>

using namespace std;

template<class T>
auto has_size(int) -> decltype(std::declval<T>().size(), std::true_type{});

template<class T>
std::false_type has_size(...);

//template<class T>
//inline constexpr bool has_size_v = decltype(has_size<T>(0))::value;

template<class T>
auto describe(const T& t) -> std::enable_if_t<decltype(has_size<T>(0))::value, std::size_t> 
{ 
    return t.size(); 
}

template<class T>
auto describe(const T&) -> std::enable_if_t<!decltype(has_size<T>(0))::value, std::size_t> 
{ 
    return 1; 
}

int main()
{
    static_assert(decltype(has_size<vector<int>>(0))::value == true);
    static_assert(decltype(has_size<int>(0))::value == false);

    std::vector<int> v1{2,3,4};
    cout << describe(v1) << endl;

    int x = 2;
    cout << describe(x) << endl;
}
