#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "lambda_examples.hpp"

using namespace lambdas;

TEST(Lambda, Add)
{
    EXPECT_EQ(add(20, 30), 50);
    EXPECT_EQ(add(-5, 5), 0);
}

TEST(Lambda, AccumulateUsesInitialValue)
{
    EXPECT_EQ(sum_with_init({1, 2, 3, 4, 5}, 15), 30);
    EXPECT_EQ(sum_with_init({}, 7), 7);
}

TEST(Lambda, SortComparator)
{
    EXPECT_EQ(sorted_ascending({3, 1, 4, 1, 5, 9}), (std::vector<int>{1, 1, 3, 4, 5, 9}));
    EXPECT_TRUE(sorted_ascending({}).empty());
}

TEST(Lambda, PassedThroughStdFunction)
{
    EXPECT_EQ(perform_operation([](int a, int b) { return a + b; }, 10, 30), 40);
    EXPECT_EQ(perform_operation([](int a, int b) { return a * b; }, 6, 7), 42);
}

TEST(Lambda, CaptureByValueIgnoresLaterChanges)
{
    EXPECT_EQ(capture_by_value(), 10);
}

TEST(Lambda, CaptureByReferenceSeesLaterChanges)
{
    EXPECT_EQ(capture_by_reference(), 99);
}

TEST(Lambda, MutableModifiesOnlyItsOwnCopy)
{
    auto r = mutable_counter();
    EXPECT_EQ(r.first_call, 1);
    EXPECT_EQ(r.second_call, 2);  // state persists between calls
    EXPECT_EQ(r.original, 0);     // outer variable untouched
}

TEST(Lambda, InitCaptureMovesUniquePtr)
{
    EXPECT_EQ(init_capture_move(20), 20);
}

TEST(Lambda, GenericLambdaWorksForManyTypes)
{
    auto g = make_generic_adder();
    EXPECT_EQ(g(1, 2), 3);
    EXPECT_DOUBLE_EQ(g(1.5, 2.5), 4.0);
    EXPECT_EQ(g(std::string("ab"), std::string("cd")), "abcd");
}

TEST(Lambda, ReturnedLambdaKeepsItsCapture)
{
    auto triple = make_multiplier(3);
    auto times10 = make_multiplier(10);
    EXPECT_EQ(triple(7), 21);
    EXPECT_EQ(times10(7), 70);
}

TEST(Lambda, RunsOnAThread)
{
    EXPECT_EQ(run_on_thread(21), 42);
}

// Compile-time facts about lambdas.
TEST(Lambda, CaptureLessLambdaConvertsToFunctionPointer)
{
    int (*fp)(int, int) = [](int a, int b) { return a + b; };
    EXPECT_EQ(fp(2, 3), 5);
}

TEST(Lambda, MoveOnlyCaptureMakesLambdaMoveOnly)
{
    auto up = std::make_unique<int>(1);
    auto f = [up = std::move(up)] { return *up; };
    static_assert(!std::is_copy_constructible_v<decltype(f)>);
    static_assert(std::is_move_constructible_v<decltype(f)>);
    EXPECT_EQ(f(), 1);
}
