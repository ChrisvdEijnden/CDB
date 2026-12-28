#ifndef CDB_VECTOR_HPP
#define CDB_VECTOR_HPP

#include <iostream>
#include <stdexcept>

template <typename T>
class Vector
{
private:
    T* data;
    size_t _size;
    size_t _capacity;
    void resize(size_t new_capacity)
    {
        T* new_data = new T[new_capacity];
        for (size_t i = 0; i < _size; i++)
            new_data[i] = data[i];

        delete[] data;
        data = new_data;
        _capacity = new_capacity;
    }

public:
    // default constructor
    Vector(): data(nullptr), _size(0), _capacity(0) {}

    // Copy constructor
    Vector(const Vector &v)
    {
        _size = v._size;
        _capacity = v._capacity;
        data = new T[_capacity];
        for (size_t i = 0; i < _size; i++)
        {
            data[i] = v.data[i];
        }
    }

    // move constructor
    Vector(Vector&& v) noexcept
    {
        _size = v._size;
        _capacity = v._capacity;
        data = v.data;

        v.data = nullptr;
        v._size = 0;
        v._capacity = 0;
    }

    // destructor
    ~Vector()
    {
        delete[] data;
    }

    // move assignment
    Vector& operator=(const Vector& v)          // take b = a
    {
        if (this == &v)
            return *this;

        for (size_t i=0; i<v._size; i++)        // v._size = a._size
        {
            if (i < _size)                      // while a > b replace
            {
                std::cout << "overwrite data[" << i << "]\n";
                data[i] = v.data[i];
                continue;
            }
            std::cout << "push back data[" << i << "]\n";
            push_back(v.data[i]);               // after that append
        }

        size_t excess = _size-v._size;
        for (size_t i=0; i<excess; i++)
        {
            std::cout << "pop back data[" << i + _size << "]\n";
            pop_back();                     // pop excess data
        }

        return *this;
    }

    // copy assignment
    Vector& operator=(Vector&& v) noexcept
    {
        if (this == &v)
            return *this;

        delete[] data;

        data = v.data;
        _size = v._size;
        _capacity = v._capacity;

        v.data = nullptr;
        v._size = 0;
        v._capacity = 0;

        return *this;
    }

    bool empty() const
    {
        return _size == 0;
    }

    size_t size() const
    {
        return _size;
    }
    size_t capacity() const
    {
        return _capacity;
    }
    
    T& operator[](size_t index)
    {
        if (index >= _size)
        {
            throw std::out_of_range("index out of range");
        }
        return data[index];
    }
    const T& operator[](size_t index) const
    {
        if (index >= _size)
        {
            throw std::out_of_range("index out of range");
        }
        return data[index];
    }

    void push_back(const T& value)
    {
        if (_size == _capacity)
        {
            size_t new_capacity = (_capacity == 0) ? 1 : _capacity * 2; // double the size of the vector
            resize(new_capacity);
        }
        data[_size++] = value;
    }
    void pop_back()
    {
        if (_size > 0)
        {
            --_size;
        }
    }

    size_t find(const T& value) const
    {
        for (size_t i = 0; i < _size; i++)
        {
            if (data[i] == value)
            {
                return i;
            }
        }
        throw std::out_of_range("index out of range");
    }

    T& at(const size_t index)
    {
        if (index >= _size)
        {
            throw std::out_of_range("index out of range");
        }
        return data[index];
    }
    const T& at(const size_t index) const
    {
        if (index >= _size)
        {
            throw std::out_of_range("index out of range");
        }
        return data[index];
    }

    void clear()
    {
        for (int i = _size; i > 0; i--)
        {
            pop_back();
        }
    }

    T& front()
    {
        if (_size == 0)
        {
            throw std::length_error("Vector contains no elements");
        }
        return data[0];
    }
    const T& front() const
    {
        if (_size == 0)
        {
            throw std::length_error("Vector contains no elements");
        }
        return data[0];
    }

    T& back()
    {
        if (_size == 0)
        {
            throw std::length_error("Vector contains no elements");
        }
        return data[_size-1];
    }
    const T& back() const
    {
        if (_size == 0)
        {
            throw std::length_error("Vector contains no elements");
        }
        return data[_size-1];
    }

    void insert(const size_t index, const T& value)
    {
        if (_size == _capacity)
        {
            size_t new_capacity = (_capacity == 0) ? 1 : _capacity * 2;
            resize(new_capacity);
        }

        if (index == _size)
        {
            push_back(value);
            return;
        } else if (index > _size)
        {
            throw std::out_of_range("index out of range");
        }

        for (size_t i = _size; i > index; i--)
        {
            data[i] = data[i-1];
            if (i==index+1)
            {
                data[i-1] = value;
            }
        }
        _size++;
    }
    void erase(const size_t index)
    {
        if (index >= _size)
        {
            throw std::out_of_range("index out of range");
        }

        for (size_t i = index; i + 1 < _size; i++)
        {
            data[i] = data[i+1];                // move all cells to the left
        }
        pop_back();                             // delete the last cell
    }
};

#endif //CDB_VECTOR_HPP
