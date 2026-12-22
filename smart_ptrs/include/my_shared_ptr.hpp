#pragma once

#include <cstddef>
#include <utility>
#include <atomic>
#include <iostream>
#include <type_traits>

namespace mine {

struct ControlBlock {
    std::atomic<size_t> strong{1};   // number of shared_ptrs owning the object
    // weak count goes here
    // allocator
    // deleter
};

template<typename T>
class shared_ptr {
    template<typename U> friend class shared_ptr;   // let shared_ptr<U> see our private members
private:
    T* m_ptr = nullptr;
    ControlBlock* m_cb = nullptr;

public:

    shared_ptr(T* ptr = nullptr) : m_ptr(ptr) {
        // Invariant: m_cb == nullptr  <=>  this shared_ptr is empty.
        if (ptr != nullptr)
        {
            try {
                m_cb = new ControlBlock;
            }catch(...) {
                delete ptr;
                throw;
            }
        }
    }

    // Converting constructor: shared_ptr<Derived> -> shared_ptr<Base>.
    // Shares the SAME counter as `other` (no new control block).
    template<typename U>        
    shared_ptr(const shared_ptr<U>& other) : m_ptr(other.m_ptr), m_cb(other.m_cb) {
        if (m_cb)
            m_cb->strong.fetch_add(1);
    }

    shared_ptr(const shared_ptr& other) : m_ptr(other.m_ptr), m_cb(other.m_cb) {
        if (m_cb)
            m_cb->strong.fetch_add(1);
    }

    shared_ptr(shared_ptr&& other) noexcept
        : m_ptr(std::exchange(other.m_ptr, nullptr)),
          m_cb(std::exchange(other.m_cb, nullptr)) {}

    shared_ptr& operator = (const shared_ptr& other) {
        if (this != &other) {
            release();
            m_ptr = other.m_ptr;
            m_cb = other.m_cb;
            if (m_cb)
                m_cb->strong.fetch_add(1);
        }
        return *this;
    }

    //shared_ptr(const unique_ptr<T>& other) {}
    //shared_ptr(const weak_ptr<T>& other) {}

    shared_ptr& operator = (shared_ptr&& other) noexcept {
        if (this != &other) {
            release();
            m_ptr = std::exchange(other.m_ptr, nullptr);
            m_cb = std::exchange(other.m_cb, nullptr);
        }
        return *this;
    }

    //shared_ptr& operator = (unique_ptr&& other) {}
    //shared_ptr& operator = (weak_ptr&& other) {}
        
    T* get() const {
        return m_ptr;
    }

    T* operator -> () const {
        return get();
    }

    T operator * () {
        return *get();
    }

    explicit operator bool () const {        
        if ( m_cb != nullptr && m_cb->strong > 0 )
            return true;
        else   
            return false;
    }

    size_t use_count() const {
        if (m_cb != nullptr)
            return m_cb->strong.load();
        else   
            return 0;
    }

    void reset(T* ptr = nullptr) {        
        shared_ptr temp(ptr);
        std::swap(*this, temp);
    }

    ~shared_ptr() {
        release();
    }

private:
    // Give up this object's share of ownership; leaves *this empty.
    void release() noexcept {
        if (m_cb == nullptr)
            return;
        if (m_cb->strong.fetch_sub(1) == 1) {   // we were the last owner
            delete m_ptr;
            delete m_cb;
        }
        m_ptr = nullptr;
        m_cb = nullptr;
    }
};

template<typename T, typename... Args>
shared_ptr<T> make_shared(Args&&... args) {
    // This does 2 allocations, std::make_shared is efficient, it manages in one allocation (TODO)
    return shared_ptr<T>(new T(std::forward<Args>(args)...));
}

}  // namespace mine
