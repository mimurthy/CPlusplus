#pragma once

namespace callables {

// TODO: functors: struct with operator() and state, compare with lambda

struct Adder {
  auto operator () (int x, int y) const {
    return x + y;
  }
};

// Stateful functor: keeps a count between calls (non-const operator()).
struct Counter {
  int count = 0;
  int operator()() { return ++count; }
};

// Stateful functor with read-only state (const operator()).
struct Multiplier {
  int factor;
  int operator()(int x) const { return x * factor; }
};

}  // namespace callables
