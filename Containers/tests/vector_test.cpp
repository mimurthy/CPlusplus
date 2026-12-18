#include <gtest/gtest.h>

#include "my_vector.hpp"

TEST(Vector, DefaultConstructedHasNoData) {
    mine::vector<int> v;
    EXPECT_EQ(v.data(), nullptr);
}

TEST(Vector, SizeConstructorZeroInitializes) {
    mine::vector<int> v(5);
    ASSERT_NE(v.data(), nullptr);
    for (int i = 0; i < 5; ++i) EXPECT_EQ(v.data()[i], 0) << "index " << i;
}

TEST(Vector, FillConstructorSetsEveryElement) {
    mine::vector<int> v(5, 7);
    ASSERT_NE(v.data(), nullptr);
    for (int i = 0; i < 5; ++i) EXPECT_EQ(v.data()[i], 7) << "index " << i;
}
