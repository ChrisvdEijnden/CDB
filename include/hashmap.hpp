#ifndef CDB_HASHMAP_HPP
#define CDB_HASHMAP_HPP

#include <iostream>
#include <cstring>
#include <stdexcept>

template <typename K, typename V>
class HashMap
{
private:
    struct Node
    {
        K key;
        V value;
        Node* next;

        Node(const K& k, const V& v): key(k), value(v), next(nullptr){}
    };
    Node** _buckets; // array of pointers to head of each linked list
    size_t _size;
    size_t _capacity;

    size_t get_bucket_index(const K& key) const
    {
        std::hash<K> hasher;
        return hasher(key) % _capacity;
    }

    void rehash(size_t new_capacity)
    {
        Node** new_buckets = new Node*[new_capacity]();
        for (size_t i = 0; i < _capacity; i++)
        {
            Node* current = _buckets[i];
            while (current != nullptr)
            {
                Node* next_node = current->next;
                std::hash<K> hasher;
                size_t new_index = hasher(current->key) % new_capacity;

                current->next = new_buckets[new_index];
                new_buckets[new_index] = current;

                current = next_node;
            }
        }
        delete[] _buckets;
        _buckets = new_buckets;
        _capacity = new_capacity;
    }
public:
    // default constructor
    HashMap(): _buckets(nullptr), _size(0), _capacity(0) {}

    // copy constructor
    HashMap(const HashMap &h)
    {
        _size = h._size;
        _capacity = h._capacity;
        _buckets = new Node*[_capacity]();

        for (size_t i = 0; i < _capacity; i++)
        {
            _buckets[i] = h._buckets[i];
        }
    }

    // move constructor
    HashMap(HashMap&& h) noexcept
    {
        _size = h._size;
        _capacity = h._capacity;
        _buckets = h._buckets;

        h._buckets = nullptr;
        h._size = 0;
        h._capacity = 0;
    }

    // destructor
    ~HashMap()
    {
        delete[] _buckets;
    }

    // move assignment
    HashMap& operator=(const HashMap& h)        // take b = a
    {
        if (this == &h)
            return *this;

        for (size_t i = 0; i < h._size; i++)
        {
            if (i < _size)                      // while a > b replace
            {
                std::cout << "overwrite _buckets[" << i << "]\n";
                _buckets[i] = h._buckets[i];
                continue;
            }
            std::cout << "push back _buckets[" << i << "]\n";
            _buckets[i] = h._buckets[i];        // after that append
        }

        size_t excess = _size-h._size;
        for (size_t i=0; i<excess; i++)
        {
            std::cout << "insert _buckets[" << i + _size << "]\n";
            // pop back function call
        }

        return *this;
    }

    // copy assignment
    HashMap& operator=(HashMap&& h) noexcept
    {
        if (this != &h)
            return *this;

        delete[] _buckets;

        _size = h._size;
        _capacity = h._capacity;
        _buckets = h._buckets;

        h._buckets = nullptr;
        h._size = 0;
        h._capacity = 0;

        return *this;
    }

    bool empty() const {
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

    K& operator[](size_t key)
    {
        return _buckets[key]->value;
    }
    const K& operator[](size_t key) const
    {
        return _buckets[key]->value;
    }

    V& front()
    {
        return _buckets[0]->value;
    }
    const V& front() const
    {
        return _buckets[0]->value;
    }

    V& back()
    {
        return _buckets[_size-1]->value;
    }
    const V& back() const
    {
        return _buckets[_size-1]->value;
    }

    void insert(const K& key, const V& value)
    {
        if (_size == _capacity)
        {
            size_t new_capacity = (_capacity == 0) ? 1 : _capacity * 2; // double the size of the vector
            rehash(new_capacity);
        }
        size_t index = get_bucket_index(key);

        Node* head = _buckets[index];
        while (head != nullptr)
        {
            if (head->key == key)
                head->value = value;
                break;
            head = head->next;
        }

        if (head == nullptr)
        {
            Node* new_node = new Node(key, value);
            new_node->next = _buckets[index];
            _buckets[index] = new_node;
            _size++;
        }
    }
    bool remove(const K& key)
    {
        if (_capacity == 0)
        {
            return false;
        }

        size_t index = get_bucket_index(key);

        Node* prev = nullptr;
        Node* head = _buckets[index];

        while (head != nullptr)
        {
            if (head->key == key) {
                // head node deletion
                if (prev == nullptr)
                {
                    _buckets[index] = head->next;
                }
                else
                {
                    prev->next = head->next;
                }

                delete head;
                --_size;
                return true;
            }
            prev = head;
            head = head->next;
        }
        return false;
    }

    V& get(const K& key)
    {
        if (_capacity == 0)
        {
            throw std::out_of_range("capacity is 0");
        }

        size_t index = get_bucket_index(key);

        Node* head = _buckets[index];
        while (head != nullptr)
        {
            if (head->key == key)
            {
                return head->value;
            }
            head = head->next;
        }
        throw std::out_of_range("key not found");
    }
};

#endif //CDB_HASHMAP_HPP
