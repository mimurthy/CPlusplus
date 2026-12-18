#pragma once

#include <cstddef>

namespace mine {

template<typename T>
class vector {

private:
    T *m_data = nullptr;
    size_t m_size = 0;
    size_t m_capacity = 0;

public:

    vector() : m_data(nullptr) {

    }

    vector(int size) : m_size(size), m_capacity(size) {
        m_data = new T[m_size]{};        
    }

    vector(int size, T default_value) : m_size(size), m_capacity(size) {
        m_data = new T[m_size]{default_value};        
    }

    ~vector() noexcept(true) // default noexcept(true)
    {
        delete [] m_data;
        m_data = nullptr;
    }
    
    T* data() {
        return m_data;
    }
};

}  // namespace mine
