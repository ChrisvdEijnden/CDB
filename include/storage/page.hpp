#ifndef CDB_PAGE_HPP
#define CDB_PAGE_HPP

#include <iostream>
#include <cstddef>
#include <array>
#include <cstdint>
#include <stdexcept>

using PageID = std::uint32_t;
static constexpr size_t PAGE_SIZE = 4096;

class Page
{

private:
    PageID _id;
    std::array<std::byte, PAGE_SIZE> _data;
public:
    Page(): _id(), _data{} {} // constructor
    Page(PageID id, const std::array<std::byte, PAGE_SIZE>& data)
    {
        _id = id;
        _data = data;
    }

    PageID get_id() const // return PageID
    {
        return _id;
    }

    std::byte* data() // access raw page data
    {
        return _data.data();
    }
    const std::byte* data() const
    {
        return _data.data();
    }

    void write(const std::array<std::byte, PAGE_SIZE>& data)
    {
        _data = data;
    }

    void clear()
    {
        _data.fill(std::byte{0});
    }
};

#endif //CDB_PAGE_HPP
