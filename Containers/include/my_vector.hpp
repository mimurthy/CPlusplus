#pragma once

#include <algorithm>
#include <compare>
#include <cstddef>
#include <initializer_list>
#include <utility>
#include <iterator>

namespace mine {

template<typename T>
class vector {

private:
    T *m_data = nullptr;
    size_t m_size = 0;
    size_t m_capacity = 0;

    void swap(vector& other) noexcept {
        std::swap(m_data, other.m_data);
        std::swap(m_size, other.m_size);
        std::swap(m_capacity, other.m_capacity);
    }

public:

    vector() {
    }

    vector(size_t capacity) {
        reserve(capacity);
    }

    template<typename... Args>
    void emplace_back(Args&&... args) {
        auto temp = T(std::forward<Args>(args)...);
        if ( m_capacity <= m_size) {
            reserve( m_capacity == 0 ? 1 : m_capacity * 2);
        }
        m_data[m_size++] = std::move(temp);                
    }

    void push_back(const T& elem) {
        emplace_back(elem);
    }

    void push_back(T&& elem) {
        emplace_back(std::move(elem));
    }

    void reserve(size_t capacity) {
        if ( capacity > m_capacity) {
            auto temp = new T[capacity];
            for(size_t i =0; i < m_size; i++)    
                temp[i] = std::move(m_data[i]);
            delete [] m_data;
            m_data = temp;
            m_capacity = capacity;            
        }
    }

    vector(size_t capacity, T default_value) : vector(capacity) {         
        m_size = capacity;
        for (size_t i = 0; i < capacity; ++i) {
            m_data[i] = default_value;
        }
    }

    vector(std::initializer_list<T> init) : vector(init.size()) {                
        for(const auto& val : init)
            push_back(val);
    }

    template<typename InputIt>
        requires std::forward_iterator<InputIt>      // <iterator>
    vector(InputIt first, InputIt last) {
        size_t count = std::distance(first, last);
        reserve(count);
        for( auto iter = first; iter != last; iter++) {
            push_back(*iter);
        }
    }

    [[nodiscard]] T* data() noexcept {
        return m_data;
    }

    [[nodiscard]] const T* data() const noexcept {
        return m_data;
    }

    [[nodiscard]] auto capacity() const {
        return m_capacity;
    }

    [[nodiscard]] auto size() const {
        return m_size;
    }
    
    [[nodiscard]] const T& operator [] (size_t index) const {
        return m_data[index];
    }

    [[nodiscard]] T& operator [] (size_t index) {        
        return const_cast<T&>(std::as_const(*this)[index]); //reuse the const version
    }

    vector(const vector& rhs) : vector(rhs.m_capacity) {         
        for(size_t i =0; i < rhs.m_size; i++) {
            m_data[i] = rhs.m_data[i];
        }        
        m_size = rhs.m_size;
    }    

    vector& operator = (const vector& rhs) {        
        /*if ( this != &rhs) {                   
            delete [] m_data;
            m_data = nullptr; 
            m_capacity = m_size = 0;    
            reserve(rhs.m_capacity);                       
            for(size_t i =0; i < rhs.m_size; i++) {
                m_data[i] = rhs.m_data[i];
            }        
            m_size = rhs.m_size;            
        }*/

        // copy and swap implementation
        vector temp = rhs;
        swap(temp);

        return *this;
    }

    vector(vector<T>&& rhs) noexcept(true) : m_size(rhs.m_size), m_capacity(rhs.m_capacity) {        
        m_data = std::move(rhs.m_data);
        rhs.m_capacity = rhs.m_size = 0;        
        rhs.m_data = nullptr;
    }

    vector& operator = (vector&& rhs) noexcept {
        if ( this != &rhs )
        {
            delete [] m_data;
            m_data = rhs.m_data;                
            rhs.m_data = nullptr;
            m_capacity = rhs.m_capacity;
            m_size = rhs.m_size;                
            rhs.m_capacity = rhs.m_size = 0;
        }
        
        return *this;
    }

    void clear() {
        vector fresh(m_capacity);   // size 0, same capacity
        swap(fresh);
    }

    // ---- Alternative clear() implementations (for reference) ----
    //
    // (A) Interim, cheapest. Keeps the buffer and capacity; sets size to 0.
    //     Correct for int. For types with destructors the old objects stay
    //     alive in their slots until overwritten or until ~vector() runs,
    //     because new T[n] constructs every slot up front.
    //
    //     void clear() noexcept {
    //         m_size = 0;
    //     }
    //
    //
    // (B) Target design once storage is raw memory (std::allocator or
    //     ::operator new) and elements are built with std::construct_at.
    //     Destroys only the live elements, never allocates, never throws.
    //
    //     void clear() noexcept {
    //         std::destroy(m_data, m_data + m_size);   // <memory>
    //         m_size = 0;
    //     }

    ~vector() noexcept(true) // default noexcept(true)
    {
        if (m_data != nullptr)
        {
            delete [] m_data;
            m_data = nullptr;
        }
    }

    [[nodiscard]] T* begin() noexcept { return m_data; }

    [[nodiscard]] T* end() noexcept { return m_data + m_size; }

    [[nodiscard]] const T* begin() const noexcept { return m_data; }

    [[nodiscard]] const T* end() const noexcept { return m_data + m_size; }

    [[nodiscard]] const T* cbegin() const noexcept {
        //return std::as_const(*this).begin(); // to call const overloads from non const version        
        return begin();
    }

    [[nodiscard]] const T* cend() const noexcept {
        return end();
    }

    [[nodiscard]] auto empty() const noexcept {
        return m_size == 0;
    }

    bool operator==(const vector& rhs) const noexcept {
        return m_size == rhs.m_size && std::equal(begin(), end(), rhs.begin());   // <algorithm>
    }

    auto operator<=>(const vector& rhs) const {
        return std::lexicographical_compare_three_way(begin(), end(), rhs.begin(), rhs.end());  // <algorithm>
    }

public:
    using value_type      = T;
    using size_type       = std::size_t;
    using difference_type = std::ptrdiff_t;
    using reference       = T&;
    using const_reference = const T&;
    using pointer         = T*;
    using const_pointer   = const T*;
    using iterator        = T*;
    using const_iterator  = const T*;
};

// Understand of following concepts demonstrated

// random access container understanding
// delegating constructor
// copy and move operations
// copy and swap
// noexcept
// iterators
// trait classes compliance
// emplace back
// iterators
// spaceship operator
// variadic templates
// usage of std::forward and std::move
// RAII and rule of five (ownership of new[] / delete[], destructor)
// moved-from objects left in a valid, empty state
// self-assignment and self-move safety
// aliasing hazards (push_back(v[0]) while reallocating), found with ASan
// amortized O(1) growth by doubling capacity
// const-correctness (const / non-const overloads, std::as_const)
// C++20 concepts and requires-constraints (forward_iterator range constructor)
// initializer_list constructor and overload resolution pitfalls ((5, 7) vs range)
// member type aliases (value_type, iterator, ...) and std::contiguous_iterator
// [[nodiscard]]
// unit testing with GoogleTest, plus AddressSanitizer / UBSan

// Following concepts could not be demonstrated
// Allocator objects
// raw storage with std::construct_at / std::destroy (so T need not be default-constructible,
//     and move-only types like unique_ptr work; removes the extra move= per element)
// strong exception guarantee in reserve (std::move_if_noexcept)
// constexpr / constinit / consteval (reviewed, not applied)
// explicit constructors
// custom iterator class, reverse iterators (rbegin / rend)
// remaining interface: at, front, back, pop_back, resize, shrink_to_fit, insert, erase, emplace

}  // namespace mine
