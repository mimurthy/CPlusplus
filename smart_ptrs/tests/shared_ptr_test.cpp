#include <gtest/gtest.h>

#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "my_shared_ptr.hpp"

// ---------------------------------------------------------------------------
// Compile-time checks
// ---------------------------------------------------------------------------
static_assert(std::is_nothrow_move_constructible_v<mine::shared_ptr<int>>);
static_assert(std::is_nothrow_move_assignable_v<mine::shared_ptr<int>>);
static_assert(std::is_copy_constructible_v<mine::shared_ptr<int>>);
static_assert(std::is_copy_assignable_v<mine::shared_ptr<int>>);
// operator bool must be explicit
static_assert(!std::is_convertible_v<mine::shared_ptr<int>, bool>);
static_assert(std::is_constructible_v<bool, mine::shared_ptr<int>>);

// ---------------------------------------------------------------------------
// Counts constructions/destructions so tests can verify ownership.
// ---------------------------------------------------------------------------
struct Tracked {
    static inline int alive = 0;
    int value;
    explicit Tracked(int v = 0) : value(v) { ++alive; }
    Tracked(const Tracked& o) : value(o.value) { ++alive; }
    ~Tracked() { --alive; }
};

struct Base {
    static inline int alive = 0;
    Base() { ++alive; }
    virtual ~Base() { --alive; }
};
struct Derived : Base {};

class SharedPtrTest : public ::testing::Test {
protected:
    void SetUp() override { Tracked::alive = 0; Base::alive = 0; }
    void TearDown() override {
        EXPECT_EQ(Tracked::alive, 0) << "Tracked objects leaked";
        EXPECT_EQ(Base::alive, 0) << "Base/Derived objects leaked";
    }
};

// ---------------------------------------------------------------------------
// Construction
// ---------------------------------------------------------------------------
TEST_F(SharedPtrTest, DefaultConstructedIsEmpty) {
    mine::shared_ptr<int> p;
    EXPECT_EQ(p.get(), nullptr);
    EXPECT_EQ(p.use_count(), 0u);
    EXPECT_FALSE(static_cast<bool>(p));
}

TEST_F(SharedPtrTest, ConstructFromNullptrIsEmpty) {
    mine::shared_ptr<int> p(nullptr);
    EXPECT_EQ(p.get(), nullptr);
    EXPECT_EQ(p.use_count(), 0u);
    EXPECT_FALSE(static_cast<bool>(p));
}

TEST_F(SharedPtrTest, ConstructFromRawPointerOwnsIt) {
    mine::shared_ptr<int> p(new int(42));
    ASSERT_NE(p.get(), nullptr);
    EXPECT_EQ(*p.get(), 42);
    EXPECT_EQ(*p, 42);
    EXPECT_EQ(p.use_count(), 1u);
    EXPECT_TRUE(static_cast<bool>(p));
}

TEST_F(SharedPtrTest, ArrowOperatorReachesMembers) {
    mine::shared_ptr<Tracked> p(new Tracked(7));
    EXPECT_EQ(p->value, 7);
}

TEST_F(SharedPtrTest, DestroyingLastOwnerDeletesObject) {
    {
        mine::shared_ptr<Tracked> p(new Tracked(1));
        EXPECT_EQ(Tracked::alive, 1);
    }
    EXPECT_EQ(Tracked::alive, 0);
}

// ---------------------------------------------------------------------------
// Copy
// ---------------------------------------------------------------------------
TEST_F(SharedPtrTest, CopyConstructorSharesOwnership) {
    mine::shared_ptr<Tracked> a(new Tracked(5));
    mine::shared_ptr<Tracked> b = a;
    EXPECT_EQ(a.get(), b.get());
    EXPECT_EQ(a.use_count(), 2u);
    EXPECT_EQ(b.use_count(), 2u);
    EXPECT_EQ(Tracked::alive, 1);
}

TEST_F(SharedPtrTest, CopyFromConstSharedPtr) {
    const mine::shared_ptr<Tracked> a(new Tracked(5));
    mine::shared_ptr<Tracked> b = a;
    EXPECT_EQ(a.use_count(), 2u);
    EXPECT_EQ(a.get(), b.get());
}

TEST_F(SharedPtrTest, CopyOfEmptyIsEmpty) {
    mine::shared_ptr<int> a;
    mine::shared_ptr<int> b = a;
    EXPECT_EQ(b.get(), nullptr);
    EXPECT_EQ(b.use_count(), 0u);
}

TEST_F(SharedPtrTest, ObjectSurvivesUntilLastCopyDies) {
    mine::shared_ptr<Tracked> a(new Tracked(1));
    {
        mine::shared_ptr<Tracked> b = a;
        EXPECT_EQ(a.use_count(), 2u);
    }
    EXPECT_EQ(a.use_count(), 1u);
    EXPECT_EQ(Tracked::alive, 1);
}

TEST_F(SharedPtrTest, ManyCopiesCountCorrectly) {
    mine::shared_ptr<Tracked> a(new Tracked(1));
    std::vector<mine::shared_ptr<Tracked>> v(10, a);
    EXPECT_EQ(a.use_count(), 11u);
    v.clear();
    EXPECT_EQ(a.use_count(), 1u);
}

// ---------------------------------------------------------------------------
// Copy assignment
// ---------------------------------------------------------------------------
TEST_F(SharedPtrTest, CopyAssignmentSharesOwnership) {
    mine::shared_ptr<Tracked> a(new Tracked(1));
    mine::shared_ptr<Tracked> b;
    b = a;
    EXPECT_EQ(a.get(), b.get());
    EXPECT_EQ(a.use_count(), 2u);
}

TEST_F(SharedPtrTest, CopyAssignmentReleasesPreviousObject) {
    mine::shared_ptr<Tracked> a(new Tracked(1));
    mine::shared_ptr<Tracked> b(new Tracked(2));
    EXPECT_EQ(Tracked::alive, 2);
    b = a;
    EXPECT_EQ(Tracked::alive, 1);   // b's old object was deleted
    EXPECT_EQ(a.use_count(), 2u);
    EXPECT_EQ(b->value, 1);
}

TEST_F(SharedPtrTest, SelfCopyAssignmentIsSafe) {
    mine::shared_ptr<Tracked> a(new Tracked(1));
    auto& ref = a;
    a = ref;
    EXPECT_EQ(a.use_count(), 1u);
    EXPECT_EQ(Tracked::alive, 1);
}

TEST_F(SharedPtrTest, AssignWhenBothShareSameObject) {
    mine::shared_ptr<Tracked> a(new Tracked(1));
    mine::shared_ptr<Tracked> b = a;
    b = a;
    EXPECT_EQ(a.use_count(), 2u);
    EXPECT_EQ(Tracked::alive, 1);
}

TEST_F(SharedPtrTest, AssignEmptyReleasesOwnership) {
    mine::shared_ptr<Tracked> a(new Tracked(1));
    mine::shared_ptr<Tracked> empty;
    a = empty;
    EXPECT_EQ(a.get(), nullptr);
    EXPECT_EQ(Tracked::alive, 0);
}

// ---------------------------------------------------------------------------
// Move
// ---------------------------------------------------------------------------
TEST_F(SharedPtrTest, MoveConstructorTransfersOwnership) {
    mine::shared_ptr<Tracked> a(new Tracked(9));
    Tracked* raw = a.get() ? const_cast<Tracked*>(a.get()) : nullptr;
    mine::shared_ptr<Tracked> b = std::move(a);
    EXPECT_EQ(b.get(), raw);
    EXPECT_EQ(b.use_count(), 1u);       // count unchanged by a move
    EXPECT_EQ(a.get(), nullptr);        // NOLINT: moved-from is empty
    EXPECT_EQ(a.use_count(), 0u);
    EXPECT_FALSE(static_cast<bool>(a));
    EXPECT_EQ(Tracked::alive, 1);
}

TEST_F(SharedPtrTest, MoveConstructorKeepsOtherCopiesCounted) {
    mine::shared_ptr<Tracked> a(new Tracked(9));
    mine::shared_ptr<Tracked> b = a;
    mine::shared_ptr<Tracked> c = std::move(a);
    EXPECT_EQ(b.use_count(), 2u);
    EXPECT_EQ(c.use_count(), 2u);
}

TEST_F(SharedPtrTest, MoveFromEmptyIsSafe) {
    mine::shared_ptr<int> a;
    mine::shared_ptr<int> b = std::move(a);
    EXPECT_EQ(b.get(), nullptr);
}

TEST_F(SharedPtrTest, MoveAssignmentTransfersOwnership) {
    mine::shared_ptr<Tracked> a(new Tracked(1));
    mine::shared_ptr<Tracked> b;
    b = std::move(a);
    EXPECT_EQ(b.use_count(), 1u);
    EXPECT_EQ(a.get(), nullptr);        // NOLINT
    EXPECT_EQ(Tracked::alive, 1);
}

TEST_F(SharedPtrTest, MoveAssignmentReleasesPreviousObject) {
    mine::shared_ptr<Tracked> a(new Tracked(1));
    mine::shared_ptr<Tracked> b(new Tracked(2));
    b = std::move(a);
    EXPECT_EQ(Tracked::alive, 1);
    EXPECT_EQ(b->value, 1);
}

TEST_F(SharedPtrTest, SelfMoveAssignmentIsSafe) {
    mine::shared_ptr<Tracked> a(new Tracked(1));
    auto& ref = a;
    a = std::move(ref);
    EXPECT_EQ(a.use_count(), 1u);
    EXPECT_EQ(Tracked::alive, 1);
}

TEST_F(SharedPtrTest, MovedFromCanBeReassigned) {
    mine::shared_ptr<Tracked> a(new Tracked(1));
    mine::shared_ptr<Tracked> b = std::move(a);
    a = mine::shared_ptr<Tracked>(new Tracked(2));
    EXPECT_EQ(a->value, 2);
    EXPECT_EQ(Tracked::alive, 2);
}

TEST_F(SharedPtrTest, WorksInsideVectorGrowth) {
    std::vector<mine::shared_ptr<Tracked>> v;
    for (int i = 0; i < 100; ++i)
        v.emplace_back(new Tracked(i));      // forces reallocation (moves)
    EXPECT_EQ(Tracked::alive, 100);
    for (int i = 0; i < 100; ++i) {
        EXPECT_EQ(v[i].use_count(), 1u);
        EXPECT_EQ(v[i]->value, i);
    }
}

// ---------------------------------------------------------------------------
// reset
// ---------------------------------------------------------------------------
TEST_F(SharedPtrTest, ResetToNullReleasesObject) {
    mine::shared_ptr<Tracked> a(new Tracked(1));
    a.reset();
    EXPECT_EQ(a.get(), nullptr);
    EXPECT_EQ(a.use_count(), 0u);
    EXPECT_EQ(Tracked::alive, 0);
}

TEST_F(SharedPtrTest, ResetToNewPointerReplacesObject) {
    mine::shared_ptr<Tracked> a(new Tracked(1));
    a.reset(new Tracked(2));
    EXPECT_EQ(a->value, 2);
    EXPECT_EQ(a.use_count(), 1u);
    EXPECT_EQ(Tracked::alive, 1);
}

TEST_F(SharedPtrTest, ResetOnlyAffectsThisOwner) {
    mine::shared_ptr<Tracked> a(new Tracked(1));
    mine::shared_ptr<Tracked> b = a;
    a.reset();
    EXPECT_EQ(b.use_count(), 1u);
    EXPECT_EQ(Tracked::alive, 1);
}

TEST_F(SharedPtrTest, ResetOnEmptyIsSafe) {
    mine::shared_ptr<int> a;
    a.reset();
    a.reset(new int(3));
    EXPECT_EQ(*a, 3);
}

// ---------------------------------------------------------------------------
// Converting constructor (Derived -> Base)
// ---------------------------------------------------------------------------
TEST_F(SharedPtrTest, ConvertingConstructorSharesCounter) {
    mine::shared_ptr<Derived> d(new Derived);
    mine::shared_ptr<Base> b = d;
    EXPECT_EQ(d.use_count(), 2u);
    EXPECT_EQ(b.use_count(), 2u);
    EXPECT_EQ(Base::alive, 1);
}

TEST_F(SharedPtrTest, ConvertedPointerKeepsObjectAlive) {
    mine::shared_ptr<Base> b;
    {
        mine::shared_ptr<Derived> d(new Derived);
        b = d;                                  // converting ctor + move assign
    }
    EXPECT_EQ(Base::alive, 1);
    EXPECT_EQ(b.use_count(), 1u);
    b.reset();
    EXPECT_EQ(Base::alive, 0);
}

TEST_F(SharedPtrTest, ConvertingFromEmptyGivesEmpty) {
    mine::shared_ptr<Derived> d;
    mine::shared_ptr<Base> b = d;
    EXPECT_EQ(b.use_count(), 0u);
    EXPECT_EQ(b.get(), nullptr);
}

TEST_F(SharedPtrTest, ConstructBaseFromDerivedRawPointer) {
    mine::shared_ptr<Base> b(new Derived);
    EXPECT_EQ(b.use_count(), 1u);
    EXPECT_EQ(Base::alive, 1);
}
