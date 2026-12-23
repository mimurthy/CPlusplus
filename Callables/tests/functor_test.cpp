#include <gtest/gtest.h>

#include <algorithm>
#include <functional>
#include <type_traits>
#include <vector>

#include "functors.hpp"

using namespace callables;

// ---- stateless functor ----------------------------------------------------

TEST(Functor, StatelessAdder)
{
    Adder add;
    EXPECT_EQ(add(2, 3), 5);
    EXPECT_EQ(add(-4, 4), 0);
}

TEST(Functor, CallableOnConstObject)
{
    const Adder add;
    EXPECT_EQ(add(10, 5), 15);
}

TEST(Functor, TemporaryCanBeCalledDirectly)
{
    EXPECT_EQ(Adder{}(1, 2), 3);
}

// ---- stateful functors ----------------------------------------------------

TEST(Functor, CounterKeepsStateBetweenCalls)
{
    Counter c;
    EXPECT_EQ(c(), 1);
    EXPECT_EQ(c(), 2);
    EXPECT_EQ(c(), 3);
    EXPECT_EQ(c.count, 3);  // state is readable from outside
}

TEST(Functor, SeparateObjectsHaveIndependentState)
{
    Counter a, b;
    a(); a();
    EXPECT_EQ(a.count, 2);
    EXPECT_EQ(b.count, 0);
}

TEST(Functor, CopyHasItsOwnState)
{
    Counter a;
    a(); a();
    Counter b = a;  // copies count == 2
    a();
    b();
    EXPECT_EQ(a.count, 3);
    EXPECT_EQ(b.count, 3);
    a();
    EXPECT_EQ(a.count, 4);
    EXPECT_EQ(b.count, 3);  // b did not follow a
}

TEST(Functor, AlgorithmsTakeTheFunctorByValue)
{
    // std::generate copies the functor, so the caller's object is not updated.
    std::vector<int> v(3);
    Counter original;
    std::generate(v.begin(), v.end(), original);
    EXPECT_EQ(original.count, 0);  // the copy was incremented, not this one
    EXPECT_EQ(v, (std::vector<int>{1, 2, 3}));
}

// ---- functor vs lambda ----------------------------------------------------

TEST(Functor, EquivalentToLambda)
{
    Multiplier functor{3};
    auto lambda = [factor = 3](int x) { return x * factor; };

    for (int x : {-2, 0, 1, 7, 100})
        EXPECT_EQ(functor(x), lambda(x));
}

TEST(Functor, LambdaIsAClassTypeLikeAFunctor)
{
    auto lambda = [](int x) { return x; };
    static_assert(std::is_class_v<decltype(lambda)>);
    static_assert(std::is_class_v<Multiplier>);
    // A capture-less lambda is as small as an empty functor; captures add members.
    int k = 1;
    auto capturing = [k](int x) { return x + k; };
    static_assert(sizeof(capturing) == sizeof(int));
    EXPECT_EQ(capturing(1), 2);
}

TEST(Functor, StatelessFunctorAndCapturelessLambdaAreBothEmpty)
{
    auto lambda = [](int a, int b) { return a + b; };
    static_assert(std::is_empty_v<Adder>);
    static_assert(std::is_empty_v<decltype(lambda)>);
    SUCCEED();
}

// ---- with standard algorithms --------------------------------------------

TEST(Functor, TransformWithFunctor)
{
    std::vector<int> in{1, 2, 3, 4};
    std::vector<int> out(in.size());
    std::transform(in.begin(), in.end(), out.begin(), Multiplier{10});
    EXPECT_EQ(out, (std::vector<int>{10, 20, 30, 40}));
}

TEST(Functor, AdderWithBinaryTransform)
{
    std::vector<int> a{1, 2, 3}, b{10, 20, 30}, out(3);
    std::transform(a.begin(), a.end(), b.begin(), out.begin(), Adder{});
    EXPECT_EQ(out, (std::vector<int>{11, 22, 33}));
}

// ---- standard library functors -------------------------------------------

TEST(Functor, StdGreaterSortsDescending)
{
    std::vector<int> v{3, 1, 4, 1, 5, 9};
    std::sort(v.begin(), v.end(), std::greater<>{});
    EXPECT_EQ(v, (std::vector<int>{9, 5, 4, 3, 1, 1}));
}

TEST(Functor, StdPlusMatchesAdder)
{
    std::plus<int> plus;
    Adder add;
    for (int x : {-3, 0, 8})
        EXPECT_EQ(plus(x, 5), add(x, 5));
}

TEST(Functor, StdFunctionCanHoldAFunctor)
{
    std::function<int(int, int)> f = Adder{};
    EXPECT_EQ(f(4, 6), 10);
    f = std::plus<int>{};
    EXPECT_EQ(f(4, 6), 10);
}
