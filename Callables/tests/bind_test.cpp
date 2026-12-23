#include <gtest/gtest.h>

#include <algorithm>
#include <functional>
#include <vector>

#include "bind_examples.hpp"

using namespace callables;
using namespace std::placeholders;

TEST(Bind, FixAnArgument)
{
    auto add10 = std::bind(add, 10, _1);
    EXPECT_EQ(add10(5), 15);
    EXPECT_EQ(add10(-10), 0);
}

TEST(Bind, ReorderArgumentsWithPlaceholders)
{
    auto reversedSub = std::bind(sub, _2, _1);
    EXPECT_EQ(reversedSub(3, 10), 7);  // sub(10, 3)
}

TEST(Bind, BindAMemberFunction)
{
    Account acc;
    auto dep = std::bind(&Account::deposit, &acc, _1);  // object pointer comes first
    EXPECT_EQ(dep(50), 150);
    EXPECT_EQ(acc.balance, 150);
}

TEST(Bind, CopiesArgumentsByDefault)
{
    int n = 0;
    auto byCopy = std::bind(increment, n);
    byCopy();
    EXPECT_EQ(n, 0);  // incremented its own copy
}

TEST(Bind, StdRefBindsByReference)
{
    int n = 0;
    auto byRef = std::bind(increment, std::ref(n));
    byRef();
    byRef();
    EXPECT_EQ(n, 2);
}

TEST(Bind, SameResultAsLambda)
{
    auto add10 = std::bind(add, 10, _1);
    auto lambda = [](int x) { return add(10, x); };
    for (int x : {-1, 0, 7, 100})
        EXPECT_EQ(add10(x), lambda(x));
}

TEST(Bind, MemFnWithAlgorithm)
{
    std::vector<Account> accounts(3);
    accounts[1].balance = 5;
    std::vector<int> out(3);
    std::transform(accounts.begin(), accounts.end(), out.begin(), std::mem_fn(&Account::get));
    EXPECT_EQ(out, (std::vector<int>{100, 5, 100}));
}

TEST(Bind, StoredInStdFunction)
{
    std::function<int(int)> f = std::bind(add, 10, _1);
    EXPECT_EQ(f(1), 11);
}
