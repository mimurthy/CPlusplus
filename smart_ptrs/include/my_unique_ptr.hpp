#pragma once

#include <cstddef>
#include <utility>

namespace mine {

template<typename T>
class unique_ptr {
private:
    T* m_ptr = nullptr;

public:
    unique_ptr() noexcept = default;

    explicit unique_ptr(T* ptr) noexcept : m_ptr(ptr) {}

    // Sole ownership: no copying.
    unique_ptr(const unique_ptr&) = delete;
    unique_ptr& operator = (const unique_ptr&) = delete;

    // Moving transfers ownership and leaves `other` empty.
    unique_ptr(unique_ptr&& other) noexcept
        : m_ptr(other.release()) {}

    unique_ptr& operator = (unique_ptr&& other) noexcept {
        if (this != &other)
            reset(other.release());
        return *this;
    }

    // Delete the owned object (if any) and take ownership of `ptr`.
    void reset(T* ptr = nullptr) noexcept {
        T* old = std::exchange(m_ptr, ptr);   // store the new pointer first,
        delete old;                           // then delete the old object
    }

    // Give up ownership WITHOUT deleting; the caller becomes responsible.
    T* release() noexcept {
        return std::exchange(m_ptr, nullptr);
    }

    void swap(unique_ptr& other) noexcept {
        std::swap(m_ptr, other.m_ptr);
    }

    T* get() const noexcept { return m_ptr; }

    T& operator * () const { return *m_ptr; }

    T* operator -> () const noexcept { return m_ptr; }

    explicit operator bool () const noexcept { return m_ptr != nullptr; }

    ~unique_ptr() {
        delete m_ptr;
    }
};

template<typename T>
void swap(unique_ptr<T>& a, unique_ptr<T>& b) noexcept {
    a.swap(b);
}

template<typename T, typename... Args>
unique_ptr<T> make_unique(Args&&... args) {
    return unique_ptr<T>(new T(std::forward<Args>(args)...));
}

}  // namespace mine
