#pragma once

#include <functional>

#include "function_pointers.hpp"  // reuses add() and sub()

namespace callables {

// std::bind and std::mem_fn: fix/reorder arguments, bind member functions, std::ref.

inline void increment(int& x) { ++x; }

struct Account {
    int balance = 100;
    int deposit(int amount) { balance += amount; return balance; }
    int get() const { return balance; }
};

}  // namespace callables
