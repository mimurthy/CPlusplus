#pragma once

#include <cstddef>
#include <type_traits>
#include <utility>

namespace mine {

template<typename... Args>
class tuple;

template<typename Head, typename... Tail>
class tuple<Head, Tail...> : public tuple<Tail...> {    

    public:
    Head val;
    tuple(Head head, Tail... tail) : tuple<Tail...>(tail...), val(head) {

    }
};

template<>
class tuple<> {

};


}
