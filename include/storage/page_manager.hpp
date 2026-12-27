#ifndef CDB_PAGE_MANAGER_HPP
#define CDB_PAGE_MANAGER_HPP

#include <cstddef>
#include <array>
#include "page.hpp"
#include <fstream>
#include "../containers/vector.hpp"

class PageManager
{
private:
    Vector<Page> pages;
    Vector<PageID> free_pages;

    bool is_free(PageID id) const
    {
        for (size_t i = 0; i < free_pages.size(); i++)
        {
            if (free_pages[i] == id)
            {
                return true;
            }
        }
        return false;
    }

public:
    PageManager() = default;

    PageID allocate_page()
    {
        if (!free_pages.empty())
        {
            PageID id = free_pages.back();
            free_pages.pop_back();
            return id;
        }

        PageID id = pages.size();
        pages.push_back(Page(id));
        return id;
    }

    PageID create_page(const std::array<std::byte, PAGE_SIZE>& data)
    {
        PageID id = allocate_page();
        write_page(id, data);
        return id;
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

    void free_page(PageID id)
    {
        if (is_free(id))
            return;
        pages.at(id).clear();
        free_pages.push_back(id);
    }
};

#endif //CDB_PAGE_MANAGER_HPP
