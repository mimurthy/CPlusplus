#pragma once

#include <algorithm>
#include <functional>
#include <memory>
#include <numeric>
#include <thread>
#include <utility>
#include <vector>

namespace lambdas {

// A lambda stored in a variable, called like a function.
inline int add(int x, int y)
{
    auto adder = [](int a, int b) { return a + b; };
    return adder(x, y);
}

// Lambda as a binary operation for std::accumulate.
inline int sum_with_init(const std::vector<int>& v, int init)
{
    return std::accumulate(v.begin(), v.end(), init,
                           [](int total, int arg) { return total + arg; });
}

// Lambda as a comparator for std::sort.
inline std::vector<int> sorted_ascending(std::vector<int> v)
{
    std::sort(v.begin(), v.end(), [](const int& a, const int& b) { return a < b; });
    return v;
}

// Lambda passed through std::function.
inline int perform_operation(const std::function<int(int, int)>& fn, int x, int y)
{
    return fn(x, y);
}

// Capture by value: the lambda keeps its own copy, later changes are not seen.
inline int capture_by_value()
{
    int x = 10;
    auto f = [x]() { return x; };
    x = 99;
    return f();  // 10
}

// Capture by reference: the lambda sees later changes.
inline int capture_by_reference()
{
    int x = 10;
    auto f = [&x]() { return x; };
    x = 99;
    return f();  // 99
}

// `mutable` lets a by-value capture be modified; the original is untouched.
struct MutableResult {
    int first_call;
    int second_call;
    int original;
};
inline MutableResult mutable_counter()
{
    int count = 0;
    auto next = [count]() mutable { return ++count; };
    int a = next();
    int b = next();
    return {a, b, count};  // {1, 2, 0}
}

// Init-capture (C++14) moves a move-only object into the lambda.
inline int init_capture_move(int value)
{
    auto up = std::make_unique<int>(value);
    auto f = [up = std::move(up)]() { return *up; };
    return f();
}

// Generic lambda (C++14): one lambda, many types.
inline auto make_generic_adder()
{
    return [](auto a, auto b) { return a + b; };
}

// Lambda returned from a function, capturing its argument.
inline std::function<int(int)> make_multiplier(int factor)
{
    return [factor](int x) { return x * factor; };
}

// Lambda run on a thread.
inline int run_on_thread(int x)
{
    int result = 0;
    std::thread t([&result, x] { result = x * 2; });
    t.join();
    return result;
}

}  // namespace lambdas
