// std::enable_if
//
// to_text(x): serialize a value to std::string, choosing the implementation
// at compile time. One overload per category; enable_if makes the conditions
// mutually exclusive so exactly one overload is viable for any argument.

#include <cassert>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

// ---------------------------------------------------------------- traits ---

// Detection idiom: does T have begin() and end()?
template<class T, class = void>
struct is_iterable : std::false_type {};

template<class T>
struct is_iterable<T, std::void_t<decltype(std::declval<const T&>().begin()),
                                  decltype(std::declval<const T&>().end())>>
    : std::true_type {};

// Detection idiom: does T have a nested mapped_type (map-like)?
template<class T, class = void>
struct is_map_like : std::false_type {};

template<class T>
struct is_map_like<T, std::void_t<typename T::mapped_type>> : std::true_type {};

// Basic categories. T here is what deduction gives for a `const T&` parameter,
// so it has no top-level const or reference.
template<class T> inline constexpr bool is_bool_v    = std::is_same_v<T, bool>;
template<class T> inline constexpr bool is_number_v  = (std::is_integral_v<T> || std::is_floating_point_v<T>) && !is_bool_v<T>;
template<class T> inline constexpr bool is_stringy_v = std::is_convertible_v<const T&, std::string>;
template<class T> inline constexpr bool is_iterable_v = is_iterable<T>::value;

// Derived categories. Strings are iterable too, so carve them out.
template<class T> inline constexpr bool is_map_v       = is_iterable_v<T> && !is_stringy_v<T> && is_map_like<T>::value;
template<class T> inline constexpr bool is_container_v = is_iterable_v<T> && !is_stringy_v<T> && !is_map_like<T>::value;

// "Everything else" = none of the above.
template<class T> inline constexpr bool is_unsupported_v =
    !(is_bool_v<T> || is_number_v<T> || is_stringy_v<T> || is_map_v<T> || is_container_v<T>);

// ---------------------------------------------------------- declarations ---
// Forward-declare every overload: the container and map overloads call
// to_text on their elements, and a dependent call only sees overloads that were
// declared before it (ADL only searches std for std types).

template<class T> std::enable_if_t<is_bool_v<T>,        std::string> to_text(const T&);
template<class T> std::enable_if_t<is_number_v<T>,      std::string> to_text(const T&);
template<class T> std::enable_if_t<is_stringy_v<T>,     std::string> to_text(const T&);
template<class T> std::enable_if_t<is_container_v<T>,   std::string> to_text(const T&);
template<class T> std::enable_if_t<is_map_v<T>,         std::string> to_text(const T&);
template<class T> std::enable_if_t<is_unsupported_v<T>, std::string> to_text(const T&);

// ----------------------------------------------------------- definitions ---

template<class T>
std::enable_if_t<is_bool_v<T>, std::string> to_text(const T& v)
{
    return v ? "true" : "false";
}

template<class T>
std::enable_if_t<is_number_v<T>, std::string> to_text(const T& v)
{
    std::ostringstream os;
    os << +v;               // unary + so char types print as numbers
    return os.str();
}

template<class T>
std::enable_if_t<is_stringy_v<T>, std::string> to_text(const T& v)
{
    return "\"" + std::string(v) + "\"";
}

template<class T>
std::enable_if_t<is_container_v<T>, std::string> to_text(const T& v)
{
    std::string out = "[";
    bool first = true;
    for (const auto& e : v) {
        if (!first) out += ", ";
        first = false;
        out += to_text(e);
    }
    return out + "]";
}

template<class T>
std::enable_if_t<is_map_v<T>, std::string> to_text(const T& v)
{
    std::string out = "{";
    bool first = true;
    for (const auto& [k, val] : v) {
        if (!first) out += ", ";
        first = false;
        out += to_text(k) + ": " + to_text(val);
    }
    return out + "}";
}

template<class T>
std::enable_if_t<is_unsupported_v<T>, std::string> to_text(const T&)
{
    return "<unsupported>";
}

// ------------------------------------------------------------------ main ---

struct S {};

int main()
{
    const char* cstr = "world";

    assert(to_text(true) == "true");
    assert(to_text(false) == "false");
    assert(to_text(7) == "7");
    assert(to_text(3.5) == "3.5");
    assert(to_text(std::string("hi")) == "\"hi\"");
    assert(to_text("lit") == "\"lit\"");
    assert(to_text(cstr) == "\"world\"");
    assert(to_text(std::vector<int>{1, 2, 3}) == "[1, 2, 3]");
    assert(to_text(std::vector<std::string>{"a", "b"}) == "[\"a\", \"b\"]");
    assert((to_text(std::vector<std::vector<int>>{{1}, {2, 3}}) == "[[1], [2, 3]]"));
    assert((to_text(std::map<int, int>{{1, 2}, {3, 4}}) == "{1: 2, 3: 4}"));
    assert((to_text(std::map<std::string, std::vector<int>>{{"x", {1, 2}}}) == "{\"x\": [1, 2]}"));
    assert(to_text(std::vector<std::map<int, bool>>{{{1, true}}}) == "[{1: true}]");
    assert(to_text(S{}) == "<unsupported>");

    std::cout << to_text(true) << '\n'
              << to_text(3.5) << '\n'
              << to_text(std::vector<std::vector<int>>{{1}, {2, 3}}) << '\n'
              << to_text(std::map<std::string, std::vector<int>>{{"x", {1, 2}}}) << '\n'
              << to_text(S{}) << '\n';
}
