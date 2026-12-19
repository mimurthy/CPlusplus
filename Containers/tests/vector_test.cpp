#include <gtest/gtest.h>

#include <array>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

#include "my_vector.hpp"

// ---------------------------------------------------------------------------
// Compile-time checks: type aliases and iterator category
// ---------------------------------------------------------------------------
static_assert(std::is_same_v<mine::vector<int>::value_type, int>);
static_assert(std::is_same_v<mine::vector<int>::iterator, int*>);
static_assert(std::is_same_v<mine::vector<int>::const_iterator, const int*>);
static_assert(std::contiguous_iterator<mine::vector<int>::iterator>);
static_assert(std::random_access_iterator<mine::vector<int>::const_iterator>);
static_assert(std::is_nothrow_move_constructible_v<mine::vector<int>>);
static_assert(std::is_nothrow_move_assignable_v<mine::vector<int>>);

// ---------------------------------------------------------------------------
// A type that counts copies and moves, so tests can verify forwarding.
// Copy/move assignment are counted too, because the vector assigns into slots.
// ---------------------------------------------------------------------------
struct Tracker {
    static inline int copies = 0;
    static inline int moves  = 0;
    static void reset() { copies = moves = 0; }

    int value = 0;
    Tracker() = default;
    Tracker(int v) : value(v) {}
    Tracker(const Tracker& o) : value(o.value) { ++copies; }
    Tracker(Tracker&& o) noexcept : value(o.value) { ++moves; }
    Tracker& operator=(const Tracker& o) { value = o.value; ++copies; return *this; }
    Tracker& operator=(Tracker&& o) noexcept { value = o.value; ++moves; return *this; }
};

// A type whose constructor takes several arguments.
struct Point {
    int x = 0, y = 0;
    Point() = default;
    Point(int x, int y) : x(x), y(y) {}
    bool operator==(const Point&) const = default;
};

// ---------------------------------------------------------------------------
// Construction
// ---------------------------------------------------------------------------
TEST(Vector, DefaultConstructedIsEmpty) {
    mine::vector<int> v;
    EXPECT_TRUE(v.empty());
    EXPECT_EQ(v.size(), 0u);
    EXPECT_EQ(v.capacity(), 0u);
    EXPECT_EQ(v.data(), nullptr);
    EXPECT_EQ(v.begin(), v.end());
}

TEST(Vector, CapacityConstructorReservesButHasNoElements) {
    mine::vector<int> v(10);
    EXPECT_EQ(v.size(), 0u);
    EXPECT_EQ(v.capacity(), 10u);
    EXPECT_TRUE(v.empty());
}

TEST(Vector, FillConstructorSetsEveryElement) {
    mine::vector<int> v(5, 7);
    ASSERT_EQ(v.size(), 5u);
    for (size_t i = 0; i < v.size(); ++i) EXPECT_EQ(v[i], 7) << "index " << i;
}

TEST(Vector, InitializerListCopiesValuesInOrder) {
    mine::vector<int> v{2, 4, 5, 6};
    ASSERT_EQ(v.size(), 4u);
    EXPECT_EQ(v[0], 2);
    EXPECT_EQ(v[1], 4);
    EXPECT_EQ(v[2], 5);
    EXPECT_EQ(v[3], 6);
}

TEST(Vector, EmptyBracesCallDefaultConstructor) {
    mine::vector<int> v{};
    EXPECT_TRUE(v.empty());
    EXPECT_EQ(v.data(), nullptr);
}

TEST(Vector, RangeConstructorFromStdVector) {
    std::vector<int> src{1, 2, 3, 4};
    mine::vector<int> v(src.begin(), src.end());
    ASSERT_EQ(v.size(), 4u);
    EXPECT_TRUE(std::equal(v.begin(), v.end(), src.begin()));
}

TEST(Vector, RangeConstructorFromRawArray) {
    int src[] = {9, 8, 7};
    mine::vector<int> v(std::begin(src), std::end(src));
    ASSERT_EQ(v.size(), 3u);
    EXPECT_EQ(v[0], 9);
    EXPECT_EQ(v[2], 7);
}

TEST(Vector, TwoIntegersSelectFillConstructorNotRange) {
    mine::vector<int> v(3, 5);   // must be {5,5,5}, not "range [3,5)"
    ASSERT_EQ(v.size(), 3u);
    EXPECT_EQ(v[0], 5);
    EXPECT_EQ(v[2], 5);
}

// ---------------------------------------------------------------------------
// push_back / reserve / growth
// ---------------------------------------------------------------------------
TEST(Vector, PushBackGrowsCapacityByDoubling) {
    mine::vector<int> v;
    std::vector<size_t> seen;
    for (int i = 0; i < 9; ++i) {
        v.push_back(i);
        seen.push_back(v.capacity());
    }
    EXPECT_EQ(v.size(), 9u);
    EXPECT_EQ(seen, (std::vector<size_t>{1, 2, 4, 4, 8, 8, 8, 8, 16}));
    for (int i = 0; i < 9; ++i) EXPECT_EQ(v[i], i);
}

TEST(Vector, PushBackLvalueAndRvalue) {
    mine::vector<std::string> v;
    std::string s = "lvalue";
    v.push_back(s);
    v.push_back(std::string("rvalue"));
    EXPECT_EQ(s, "lvalue");               // lvalue is left untouched
    EXPECT_EQ(v[0], "lvalue");
    EXPECT_EQ(v[1], "rvalue");
}

TEST(Vector, PushBackOwnElementWhileGrowingIsSafe) {
    // Aliasing: the argument lives inside the buffer that reserve() frees.
    mine::vector<std::string> v{std::string(40, 'a'), std::string(40, 'b')};  // full
    ASSERT_EQ(v.size(), v.capacity());
    v.push_back(v[0]);
    ASSERT_EQ(v.size(), 3u);
    EXPECT_EQ(v[2], std::string(40, 'a'));
}

TEST(Vector, ReserveDoesNotShrink) {
    mine::vector<int> v(10);
    v.reserve(4);
    EXPECT_EQ(v.capacity(), 10u);
}

TEST(Vector, ReservePreservesElements) {
    mine::vector<int> v{1, 2, 3};
    v.reserve(100);
    EXPECT_EQ(v.capacity(), 100u);
    ASSERT_EQ(v.size(), 3u);
    EXPECT_EQ(v[0], 1);
    EXPECT_EQ(v[1], 2);
    EXPECT_EQ(v[2], 3);
}

// ---------------------------------------------------------------------------
// emplace_back
// ---------------------------------------------------------------------------
TEST(Vector, EmplaceBackForwardsMultipleArguments) {
    mine::vector<Point> v;
    v.emplace_back(1, 2);
    v.emplace_back(3, 4);
    ASSERT_EQ(v.size(), 2u);
    EXPECT_EQ(v[0], Point(1, 2));
    EXPECT_EQ(v[1], Point(3, 4));
}

TEST(Vector, EmplaceBackWithNoArgumentsValueInitializes) {
    mine::vector<int> v;
    v.emplace_back();
    ASSERT_EQ(v.size(), 1u);
    EXPECT_EQ(v[0], 0);
}

TEST(Vector, EmplaceBackConstructsStringFromCountAndChar) {
    mine::vector<std::string> v;
    v.emplace_back(3, 'z');
    v.emplace_back("hi");
    EXPECT_EQ(v[0], "zzz");
    EXPECT_EQ(v[1], "hi");
}

TEST(Vector, EmplaceBackRvalueIsNeverCopied) {
    mine::vector<Tracker> v;
    v.reserve(4);                 // avoid moves caused by growth
    Tracker::reset();
    v.emplace_back(Tracker{5});
    EXPECT_EQ(Tracker::copies, 0);
    EXPECT_GE(Tracker::moves, 1);
    EXPECT_EQ(v[0].value, 5);
}

TEST(Vector, EmplaceBackLvalueIsCopied) {
    mine::vector<Tracker> v;
    v.reserve(4);
    Tracker t{7};
    Tracker::reset();
    v.emplace_back(t);
    EXPECT_GE(Tracker::copies, 1);
    EXPECT_EQ(t.value, 7);
    EXPECT_EQ(v[0].value, 7);
}

TEST(Vector, GrowthMovesInsteadOfCopying) {
    mine::vector<Tracker> v;
    for (int i = 0; i < 4; ++i) v.emplace_back(i);
    Tracker::reset();
    v.reserve(64);                // relocation of 4 elements
    EXPECT_EQ(Tracker::copies, 0);
    EXPECT_EQ(Tracker::moves, 4);
}

TEST(Vector, EmplaceBackOwnElementWhileGrowingIsSafe) {
    mine::vector<std::string> v{std::string(40, 'a')};     // full (capacity 1)
    v.emplace_back(v[0]);
    ASSERT_EQ(v.size(), 2u);
    EXPECT_EQ(v[1], std::string(40, 'a'));
}

// ---------------------------------------------------------------------------
// Copy / move
// ---------------------------------------------------------------------------
TEST(Vector, CopyConstructorMakesIndependentCopy) {
    mine::vector<int> a{1, 2, 3};
    mine::vector<int> b(a);
    ASSERT_EQ(b.size(), 3u);
    EXPECT_NE(a.data(), b.data());
    b[0] = 99;
    EXPECT_EQ(a[0], 1);
    EXPECT_EQ(b[0], 99);
}

TEST(Vector, CopyAssignmentMakesIndependentCopy) {
    mine::vector<int> a{1, 2, 3};
    mine::vector<int> b{7, 8, 9, 10, 11};
    b = a;
    ASSERT_EQ(b.size(), 3u);
    EXPECT_EQ(b, a);
    EXPECT_NE(a.data(), b.data());
}

TEST(Vector, SelfCopyAssignmentIsSafe) {
    mine::vector<int> a{1, 2, 3};
    auto& alias = a;
    a = alias;
    ASSERT_EQ(a.size(), 3u);
    EXPECT_EQ(a[2], 3);
}

TEST(Vector, MoveConstructorStealsAndEmptiesSource) {
    mine::vector<int> a{1, 2, 3};
    const int* old_data = a.data();
    mine::vector<int> b(std::move(a));
    EXPECT_EQ(b.data(), old_data);
    EXPECT_EQ(b.size(), 3u);
    EXPECT_EQ(a.size(), 0u);          // moved-from is valid and empty
    EXPECT_EQ(a.capacity(), 0u);
    EXPECT_EQ(a.data(), nullptr);
}

TEST(Vector, MoveAssignmentStealsAndEmptiesSource) {
    mine::vector<std::string> a{"x", "y"};
    mine::vector<std::string> b{"old"};
    const auto* old_data = a.data();
    b = std::move(a);
    EXPECT_EQ(b.data(), old_data);
    ASSERT_EQ(b.size(), 2u);
    EXPECT_EQ(b[1], "y");
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(a.data(), nullptr);
}

TEST(Vector, MovedFromVectorIsReusable) {
    mine::vector<int> a{1, 2, 3};
    mine::vector<int> b(std::move(a));
    a.push_back(42);
    ASSERT_EQ(a.size(), 1u);
    EXPECT_EQ(a[0], 42);
}

TEST(Vector, SelfMoveAssignmentKeepsContents) {
    mine::vector<int> a{1, 2, 3};
    auto& alias = a;
    a = std::move(alias);
    ASSERT_EQ(a.size(), 3u);
    EXPECT_EQ(a[1], 2);
}

// ---------------------------------------------------------------------------
// clear / access / iteration
// ---------------------------------------------------------------------------
TEST(Vector, ClearKeepsCapacity) {
    mine::vector<int> v{1, 2, 3, 4};
    const auto cap = v.capacity();
    v.clear();
    EXPECT_EQ(v.size(), 0u);
    EXPECT_TRUE(v.empty());
    EXPECT_EQ(v.capacity(), cap);
    v.push_back(5);                   // usable after clear
    EXPECT_EQ(v[0], 5);
}

TEST(Vector, SubscriptNonConstIsWritable) {
    mine::vector<int> v{1, 2, 3};
    v[1] = 20;
    EXPECT_EQ(v[1], 20);
}

TEST(Vector, SubscriptOnConstVectorReads) {
    const mine::vector<int> v{4, 5, 6};
    EXPECT_EQ(v[2], 6);
}

TEST(Vector, RangeForVisitsElementsInOrder) {
    mine::vector<int> v{1, 2, 3};
    int sum = 0, last = 0;
    for (int x : v) { sum += x; last = x; }
    EXPECT_EQ(sum, 6);
    EXPECT_EQ(last, 3);
}

TEST(Vector, ConstIteratorsCoverTheSameRange) {
    mine::vector<int> v{1, 2, 3};
    EXPECT_EQ(std::distance(v.cbegin(), v.cend()), 3);
    EXPECT_EQ(v.cbegin(), v.begin());
    EXPECT_EQ(v.cend(), v.end());
}

TEST(Vector, WorksWithStdAlgorithms) {
    mine::vector<int> v{3, 1, 2};
    std::sort(v.begin(), v.end());
    EXPECT_EQ(v[0], 1);
    EXPECT_EQ(v[1], 2);
    EXPECT_EQ(v[2], 3);
    EXPECT_NE(std::find(v.begin(), v.end(), 2), v.end());
}

// ---------------------------------------------------------------------------
// Comparison
// ---------------------------------------------------------------------------
TEST(Vector, EqualityComparesSizeAndElements) {
    EXPECT_EQ((mine::vector<int>{1, 2, 3}), (mine::vector<int>{1, 2, 3}));
    EXPECT_NE((mine::vector<int>{1, 2, 3}), (mine::vector<int>{1, 2, 4}));
    EXPECT_NE((mine::vector<int>{1, 2, 3}), (mine::vector<int>{1, 2}));
    EXPECT_EQ(mine::vector<int>{}, mine::vector<int>{});
}

TEST(Vector, SpaceshipOrdersLexicographically) {
    EXPECT_LT((mine::vector<int>{1, 2, 3}), (mine::vector<int>{1, 2, 4}));
    EXPECT_LT((mine::vector<int>{1, 2}),    (mine::vector<int>{1, 2, 0}));  // prefix is smaller
    EXPECT_GT((mine::vector<int>{2}),       (mine::vector<int>{1, 9, 9}));
    EXPECT_LE((mine::vector<int>{1, 2}),    (mine::vector<int>{1, 2}));
}

// ---------------------------------------------------------------------------
// Non-trivial element types (destructors run, no leaks under ASan)
// ---------------------------------------------------------------------------
TEST(Vector, HoldsStringsThroughGrowthAndCopy) {
    mine::vector<std::string> v;
    for (int i = 0; i < 20; ++i) v.push_back(std::string(30, static_cast<char>('a' + i % 26)));
    mine::vector<std::string> w = v;
    EXPECT_EQ(v, w);
    EXPECT_EQ(w[19], std::string(30, 't'));
}
