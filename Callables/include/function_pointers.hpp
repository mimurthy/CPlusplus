#pragma once
#include <type_traits>

namespace callables {

// function pointers: declare, call, pass as parameter, using-alias

typedef int(*binaryOp_typedef)(int,int);

using binaryOp = int(*)(int,int);

inline int add(int x, int y) {
    return x + y;
}

inline int sub(int x, int y) {
    return x - y;
}

inline int apply(binaryOp_typedef funcPtr, int x, int y) {
    return funcPtr(x,y);
}

inline int apply_alias(binaryOp funcPtr, int x, int y) {
    return funcPtr(x,y);
}

static_assert(std::is_same_v<binaryOp, binaryOp_typedef>);

}  // namespace callables
