#include <gtest/gtest.h>

#include <type_traits>

#include "function_pointers.hpp"

using namespace callables;

// Both spellings name the exact same type.
static_assert(std::is_same_v<binaryOp, binaryOp_typedef>);

TEST(FunctionPointer, ApplyWithTypedefParameter)
{
    EXPECT_EQ(apply(add, 2, 3), 5);
    EXPECT_EQ(apply(sub, 5, 3), 2);
}

TEST(FunctionPointer, ApplyWithAliasParameter)
{
    EXPECT_EQ(apply_alias(add, 2, 3), 5);
    EXPECT_EQ(apply_alias(sub, 5, 3), 2);
}

TEST(FunctionPointer, CallThroughVariable)
{
    binaryOp op = &add;
    EXPECT_EQ(op(10, 4), 14);
}

TEST(FunctionPointer, FunctionNameDecaysWithoutAddressOf)
{
    binaryOp withAmp = &add;
    binaryOp withoutAmp = add;
    EXPECT_EQ(withAmp, withoutAmp);
}

TEST(FunctionPointer, ReassigningChangesBehaviour)
{
    binaryOp op = add;
    EXPECT_EQ(op(10, 4), 14);
    op = sub;
    EXPECT_EQ(op(10, 4), 6);
}

TEST(FunctionPointer, TypedefAndAliasAreInterchangeable)
{
    binaryOp_typedef a = add;
    binaryOp b = a;
    EXPECT_EQ(b(1, 2), 3);
}

TEST(FunctionPointer, NullPointerIsFalsy)
{
    binaryOp op = nullptr;
    EXPECT_FALSE(op);
    op = add;
    EXPECT_TRUE(op);
}

TEST(FunctionPointer, CaptureLessLambdaConvertsToFunctionPointer)
{
    binaryOp op = [](int a, int b) { return a * b; };
    EXPECT_EQ(apply(op, 6, 7), 42);
}

TEST(FunctionPointer, CapturingLambdaDoesNotConvert)
{
    int k = 2;
    auto capturing = [k](int a, int b) { return (a + b) * k; };
    static_assert(!std::is_convertible_v<decltype(capturing), binaryOp>);
    EXPECT_EQ(capturing(1, 2), 6);
}
