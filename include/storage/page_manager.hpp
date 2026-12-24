#ifndef CDB_PAGE_MANAGER_HPP
#define CDB_PAGE_MANAGER_HPP

#include <iostream>
#include <cstddef>
#include <array>
#include <stdexcept>
#include "page.hpp"
#include "../containers/vector.hpp"

class PageManager
{
private:
    Vector<Page> pages;

public:
    PageManager();

    PageID create_page(const std::array<std::byte, PAGE_SIZE>& data)
    {
        pages.push_back(Page(pages.size(), data));
        return pages.back().get_id();
    }

    Page& get_page(PageID id)
    {
        return pages.at(id);
    }
    const Page& get_page(PageID id) const
    {
        return pages.at(id);
    }

    void write_page(PageID id, const std::array<std::byte, PAGE_SIZE>& data)
    {
        pages.at(id).write(data);
    }

    PageID allocate_page();
    void free_page(PageID id);
};

#endif //CDB_PAGE_MANAGER_HPP
