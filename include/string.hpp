#ifndef CDB_STRING_HPP
#define CDB_STRING_HPP

#include <iostream>
#include <cstring>
#include <stdexcept>
#include <utility>

class String
{
private:
    char* data;
    size_t _size;
    size_t _capacity;
    void resize(size_t new_capacity)
    {
        char* new_data = new char[new_capacity];
        for (size_t i = 0; i < _size; i++)
            new_data[i] = data[i];

        delete[] data;
        data = new_data;
        _capacity = new_capacity;
    }
public:
    // default constructor
    String(): data(nullptr), _size(0), _capacity(0) {}

    String(const char* str)
    {
        _size = strlen(str);
        _capacity = _size;
        data = new char[_capacity + 1];

        std::strcpy(data, str);
    }

    // copy constructor
    String(const String& s)
    {
        _size = s._size;
        _capacity = s._capacity;
        data = new T[_capacity];
        for (size_t i = 0; i < _size; i++)
        {
            data[i] = s.data[i];
        }
    }

    // move constructor
    String(String&& s) noexcept
    {
        _size = s._size;
        _capacity = s._capacity;
        data = s.data;

        s._capacity = 0;
        s._size = 0;
        s.data = nullptr;
    }

    // destructor
    ~String()
    {
        delete[] data;
    }

    bool empty()
    {
        return _size == 0;
    }

    size_t length() const
    {
        return _size;
    }
    size_t capacity() const
    {
        return _capacity;
    }

    String& operator=(const String& s);

    String& operator=(String&& s) noexcept
    {
        if (this == &s)
            return *this;

        delete[] data;

        _size = s._size;
        _capacity = s._capacity;
        data = s.data;

        s._capacity = 0;
        s._size = 0;
        s.data = nullptr;
        return *this;
    }

    String& operator=(const char* str);

    char& operator[](size_t index);
    const char& operator[](size_t index) const;

    void push_back(const char& value)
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

    int find(const char& value) const
    {
        for (int i = 0; i < _size; i++)
        {
            if (data[i] == value)
            {
                return i;
            }
        }
        throw std::out_of_range("index out of range");
    }

    char& at(size_t index)
    {
        if (index >= _size)
        {
            throw std::out_of_range("index out of range");
        }
        return data[index];
    }
    const char& at(size_t index) const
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

    char& front()
    {
        if (_size == 0)
        {
            throw std::length_error("String contains no elements");
        }
        return data[0];
    }
    const char& front() const
    {
        if (_size == 0)
        {
            throw std::length_error("String contains no elements");
        }
        return data[0];
    }

    char& back()
    {
        if (_size == 0)
        {
            throw std::length_error("String contains no elements");
        }
        return data[_size - 1];
    }
    const char& back() const
    {
        if (_size == 0)
        {
            throw std::length_error("String contains no elements");
        }
        return data[_size - 1];
    }

    void insert(const size_t index, const char& value)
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

            for (size_t i = index; i < _size; i++)
            {
                data[i] = data[i+1];                // move all cells to the left
            }
            pop_back();                             // delete the last cell
        }
};

#endif //CDB_STRING_HPP
