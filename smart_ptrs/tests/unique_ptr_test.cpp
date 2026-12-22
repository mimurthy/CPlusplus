#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "my_unique_ptr.hpp"

// ---------------------------------------------------------------------------
// Compile-time checks
// ---------------------------------------------------------------------------
static_assert(!std::is_copy_constructible_v<mine::unique_ptr<int>>);
static_assert(!std::is_copy_assignable_v<mine::unique_ptr<int>>);
static_assert(std::is_nothrow_move_constructible_v<mine::unique_ptr<int>>);
static_assert(std::is_nothrow_move_assignable_v<mine::unique_ptr<int>>);
static_assert(std::is_nothrow_default_constructible_v<mine::unique_ptr<int>>);
// A raw pointer must not silently become an owner.
static_assert(!std::is_convertible_v<int*, mine::unique_ptr<int>>);
static_assert(std::is_constructible_v<mine::unique_ptr<int>, int*>);
// operator bool must be explicit.
static_assert(!std::is_convertible_v<mine::unique_ptr<int>, bool>);
static_assert(std::is_constructible_v<bool, mine::unique_ptr<int>>);

// ---------------------------------------------------------------------------
// Counts live instances so tests can verify ownership and leaks.
// ---------------------------------------------------------------------------
namespace {
struct Tracked {
    static inline int alive = 0;
    int value;
    explicit Tracked(int v = 0) : value(v) { ++alive; }
    ~Tracked() { --alive; }
};
}  // namespace

class UniquePtrTest : public ::testing::Test {
protected:
    void SetUp() override { Tracked::alive = 0; }
    void TearDown() override {
        EXPECT_EQ(Tracked::alive, 0) << "Tracked objects leaked";
    }
};

// ---------------------------------------------------------------------------
// Construction and destruction
// ---------------------------------------------------------------------------
TEST_F(UniquePtrTest, DefaultConstructedIsEmpty) {
    mine::unique_ptr<int> p;
    EXPECT_EQ(p.get(), nullptr);
    EXPECT_FALSE(static_cast<bool>(p));
}

TEST_F(UniquePtrTest, ConstructFromNullptrIsEmpty) {
    mine::unique_ptr<int> p(nullptr);
    EXPECT_EQ(p.get(), nullptr);
    EXPECT_FALSE(static_cast<bool>(p));
}

TEST_F(UniquePtrTest, ConstructFromRawPointerOwnsIt) {
    mine::unique_ptr<Tracked> p(new Tracked(42));
    ASSERT_NE(p.get(), nullptr);
    EXPECT_TRUE(static_cast<bool>(p));
    EXPECT_EQ(Tracked::alive, 1);
}

TEST_F(UniquePtrTest, DestructorDeletesObject) {
    {
        mine::unique_ptr<Tracked> p(new Tracked(1));
        EXPECT_EQ(Tracked::alive, 1);
    }
    EXPECT_EQ(Tracked::alive, 0);
}

TEST_F(UniquePtrTest, DestroyingEmptyIsSafe) {
    mine::unique_ptr<Tracked> p;
}

// ---------------------------------------------------------------------------
// Access
// ---------------------------------------------------------------------------
TEST_F(UniquePtrTest, DereferenceReturnsReference) {
    mine::unique_ptr<int> p(new int(5));
    EXPECT_EQ(*p, 5);
    *p = 9;                       // must be a modifiable reference
    EXPECT_EQ(*p, 9);
}

TEST_F(UniquePtrTest, ArrowReachesMembers) {
    mine::unique_ptr<Tracked> p(new Tracked(7));
    EXPECT_EQ(p->value, 7);
    p->value = 8;
    EXPECT_EQ(p->value, 8);
}

TEST_F(UniquePtrTest, AccessorsWorkOnConstUniquePtr) {
    const mine::unique_ptr<Tracked> p(new Tracked(3));
    EXPECT_EQ(p->value, 3);
    EXPECT_EQ((*p).value, 3);
    EXPECT_NE(p.get(), nullptr);
    EXPECT_TRUE(static_cast<bool>(p));
    p->value = 4;                 // const pointer, non-const pointee
    EXPECT_EQ(p->value, 4);
}

TEST_F(UniquePtrTest, GetDoesNotTransferOwnership) {
    mine::unique_ptr<Tracked> p(new Tracked(1));
    Tracked* raw = p.get();
    EXPECT_EQ(raw, p.get());
    EXPECT_EQ(Tracked::alive, 1);
}

// ---------------------------------------------------------------------------
// Move construction
// ---------------------------------------------------------------------------
TEST_F(UniquePtrTest, MoveConstructorTransfersOwnership) {
    mine::unique_ptr<Tracked> a(new Tracked(9));
    Tracked* raw = a.get();
    mine::unique_ptr<Tracked> b = std::move(a);
    EXPECT_EQ(b.get(), raw);
    EXPECT_EQ(a.get(), nullptr);              // NOLINT: moved-from is empty
    EXPECT_FALSE(static_cast<bool>(a));
    EXPECT_EQ(Tracked::alive, 1);             // no copy, no double delete
}

TEST_F(UniquePtrTest, MoveFromEmptyIsSafe) {
    mine::unique_ptr<int> a;
    mine::unique_ptr<int> b = std::move(a);
    EXPECT_EQ(b.get(), nullptr);
}

TEST_F(UniquePtrTest, ReturnFromFunction) {
    auto make = [] { return mine::unique_ptr<Tracked>(new Tracked(5)); };
    auto p = make();
    EXPECT_EQ(p->value, 5);
    EXPECT_EQ(Tracked::alive, 1);
}

// ---------------------------------------------------------------------------
// Move assignment
// ---------------------------------------------------------------------------
TEST_F(UniquePtrTest, MoveAssignmentTransfersOwnership) {
    mine::unique_ptr<Tracked> a(new Tracked(1));
    mine::unique_ptr<Tracked> b;
    b = std::move(a);
    EXPECT_EQ(b->value, 1);
    EXPECT_EQ(a.get(), nullptr);              // NOLINT
    EXPECT_EQ(Tracked::alive, 1);
}

TEST_F(UniquePtrTest, MoveAssignmentDeletesPreviousObject) {
    mine::unique_ptr<Tracked> a(new Tracked(1));
    mine::unique_ptr<Tracked> b(new Tracked(2));
    EXPECT_EQ(Tracked::alive, 2);
    b = std::move(a);
    EXPECT_EQ(Tracked::alive, 1);             // b's old object was freed
    EXPECT_EQ(b->value, 1);
}

TEST_F(UniquePtrTest, MoveAssignEmptyDeletesPreviousObject) {
    mine::unique_ptr<Tracked> a(new Tracked(1));
    mine::unique_ptr<Tracked> empty;
    a = std::move(empty);
    EXPECT_EQ(a.get(), nullptr);
    EXPECT_EQ(Tracked::alive, 0);
}

TEST_F(UniquePtrTest, SelfMoveAssignmentIsSafe) {
    mine::unique_ptr<Tracked> a(new Tracked(1));
    auto& ref = a;
    a = std::move(ref);
    ASSERT_NE(a.get(), nullptr);
    EXPECT_EQ(a->value, 1);
    EXPECT_EQ(Tracked::alive, 1);
}

TEST_F(UniquePtrTest, MovedFromCanBeReassigned) {
    mine::unique_ptr<Tracked> a(new Tracked(1));
    mine::unique_ptr<Tracked> b = std::move(a);
    a = mine::unique_ptr<Tracked>(new Tracked(2));
    EXPECT_EQ(a->value, 2);
    EXPECT_EQ(Tracked::alive, 2);
}

// ---------------------------------------------------------------------------
// reset
// ---------------------------------------------------------------------------
TEST_F(UniquePtrTest, ResetWithNoArgumentDeletesObject) {
    mine::unique_ptr<Tracked> p(new Tracked(1));
    p.reset();
    EXPECT_EQ(p.get(), nullptr);
    EXPECT_EQ(Tracked::alive, 0);
}

TEST_F(UniquePtrTest, ResetToNewPointerDeletesOldAndOwnsNew) {
    mine::unique_ptr<Tracked> p(new Tracked(1));
    p.reset(new Tracked(2));
    EXPECT_EQ(p->value, 2);
    EXPECT_EQ(Tracked::alive, 1);
}

TEST_F(UniquePtrTest, ResetOnEmptyAdoptsPointer) {
    mine::unique_ptr<Tracked> p;
    p.reset(new Tracked(3));
    EXPECT_EQ(p->value, 3);
    EXPECT_EQ(Tracked::alive, 1);
}

TEST_F(UniquePtrTest, ResetOnEmptyWithNullIsSafe) {
    mine::unique_ptr<int> p;
    p.reset();
    p.reset(nullptr);
    EXPECT_EQ(p.get(), nullptr);
}

// ---------------------------------------------------------------------------
// release
// ---------------------------------------------------------------------------
TEST_F(UniquePtrTest, ReleaseGivesUpOwnershipWithoutDeleting) {
    mine::unique_ptr<Tracked> p(new Tracked(1));
    Tracked* raw = p.release();
    EXPECT_EQ(p.get(), nullptr);
    EXPECT_FALSE(static_cast<bool>(p));
    ASSERT_NE(raw, nullptr);
    EXPECT_EQ(Tracked::alive, 1);             // still alive: caller owns it now
    delete raw;
}

TEST_F(UniquePtrTest, ReleaseOnEmptyReturnsNull) {
    mine::unique_ptr<int> p;
    EXPECT_EQ(p.release(), nullptr);
}

TEST_F(UniquePtrTest, ReleaseThenDestroyDoesNotDelete) {
    Tracked* raw = nullptr;
    {
        mine::unique_ptr<Tracked> p(new Tracked(1));
        raw = p.release();
    }
    EXPECT_EQ(Tracked::alive, 1);             // destructor must not have deleted it
    delete raw;
}

// ---------------------------------------------------------------------------
// swap
// ---------------------------------------------------------------------------
TEST_F(UniquePtrTest, MemberSwapExchangesOwnership) {
    mine::unique_ptr<Tracked> a(new Tracked(1));
    mine::unique_ptr<Tracked> b(new Tracked(2));
    a.swap(b);
    EXPECT_EQ(a->value, 2);
    EXPECT_EQ(b->value, 1);
    EXPECT_EQ(Tracked::alive, 2);
}

TEST_F(UniquePtrTest, FreeSwapExchangesOwnership) {
    mine::unique_ptr<Tracked> a(new Tracked(1));
    mine::unique_ptr<Tracked> b;
    swap(a, b);
    EXPECT_EQ(a.get(), nullptr);
    EXPECT_EQ(b->value, 1);
}

TEST_F(UniquePtrTest, SwapWithSelfIsSafe) {
    mine::unique_ptr<Tracked> a(new Tracked(1));
    a.swap(a);
    EXPECT_EQ(a->value, 1);
    EXPECT_EQ(Tracked::alive, 1);
}

// ---------------------------------------------------------------------------
// make_unique
// ---------------------------------------------------------------------------
namespace {
struct Ctor {
    enum Kind { Default, TwoInts, CopyStr, MoveStr, MoveOnly } kind = Default;
    std::string s;
    int a = 0, b = 0;
    Ctor() = default;
    Ctor(int x, int y) : kind(TwoInts), a(x), b(y) {}
    Ctor(const std::string& str) : kind(CopyStr), s(str) {}
    Ctor(std::string&& str) : kind(MoveStr), s(std::move(str)) {}
    Ctor(std::unique_ptr<int> p) : kind(MoveOnly), a(*p) {}
};
}  // namespace

TEST_F(UniquePtrTest, MakeUniqueNoArguments) {
    auto p = mine::make_unique<Ctor>();
    EXPECT_EQ(p->kind, Ctor::Default);
}

TEST_F(UniquePtrTest, MakeUniqueOneArgument) {
    auto p = mine::make_unique<int>(5);
    EXPECT_EQ(*p, 5);
}

TEST_F(UniquePtrTest, MakeUniqueMultipleArguments) {
    auto p = mine::make_unique<Ctor>(3, 4);
    EXPECT_EQ(p->kind, Ctor::TwoInts);
    EXPECT_EQ(p->a, 3);
    EXPECT_EQ(p->b, 4);
}

TEST_F(UniquePtrTest, MakeUniqueForwardsLvalueAsLvalue) {
    std::string s = "hello";
    auto p = mine::make_unique<Ctor>(s);
    EXPECT_EQ(p->kind, Ctor::CopyStr);
    EXPECT_EQ(s, "hello");
}

TEST_F(UniquePtrTest, MakeUniqueForwardsRvalueAsRvalue) {
    std::string s = "hello";
    auto p = mine::make_unique<Ctor>(std::move(s));
    EXPECT_EQ(p->kind, Ctor::MoveStr);
    EXPECT_EQ(p->s, "hello");
}

TEST_F(UniquePtrTest, MakeUniqueAcceptsMoveOnlyArguments) {
    auto p = mine::make_unique<Ctor>(std::make_unique<int>(7));
    EXPECT_EQ(p->kind, Ctor::MoveOnly);
    EXPECT_EQ(p->a, 7);
}

TEST_F(UniquePtrTest, MakeUniqueOwnsAndDeletesObject) {
    {
        auto p = mine::make_unique<Tracked>(11);
        EXPECT_EQ(Tracked::alive, 1);
        EXPECT_EQ(p->value, 11);
    }
    EXPECT_EQ(Tracked::alive, 0);
}

// ---------------------------------------------------------------------------
// Containers
// ---------------------------------------------------------------------------
TEST_F(UniquePtrTest, WorksInsideVectorGrowth) {
    std::vector<mine::unique_ptr<Tracked>> v;
    for (int i = 0; i < 100; ++i)
        v.push_back(mine::make_unique<Tracked>(i));   // reallocation moves elements
    EXPECT_EQ(Tracked::alive, 100);
    for (int i = 0; i < 100; ++i)
        EXPECT_EQ(v[i]->value, i);
    v.erase(v.begin());                               // shifts by move assignment
    EXPECT_EQ(Tracked::alive, 99);
    EXPECT_EQ(v[0]->value, 1);
}
