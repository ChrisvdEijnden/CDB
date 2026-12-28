#ifndef CDB_PAGE_MANAGER_HPP
#define CDB_PAGE_MANAGER_HPP

#include <cstddef>
#include <array>
#include "page.hpp"
#include <fstream>
#include "../containers/vector.hpp"
#include "disk_manager.hpp"

class PageManager
{
private:
    Vector<Page> pages;             // all pages stored in memory
    Vector<PageID> mod_pages;       // modified pages that need to be flushed
    // Vector<PageID> in_mem_pages;    // pages that are loaded from disk
    Vector<PageID> free_pages;      // pages that can be reallocated
    
    DiskManager& _disk_manager;

    bool contains_id(const Vector<PageID>& vector,PageID id) const
    {
        for (size_t i = 0; i < vector.size(); i++)
            if (vector[i] == id) return true;
        return false;
    }
    bool contains_page(const Vector<Page>& vector, PageID id) const
    {
        for (size_t i = 0; i < vector.size(); i++)
            if (vector[i].get_id() == id) return true;
        return false;
    }
    size_t find_page(PageID id)
    {
        for (size_t i = 0; i < pages.size(); i++)
            if (pages[i].get_id() == id) return i;
        throw std::out_of_range("Page not found");
    }

public:
    PageManager(DiskManager& disk_manager)
        : _disk_manager(disk_manager) {}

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



    void write_page(PageID id, const std::array<std::byte, PAGE_SIZE>& data) // modifies in-mem page
    {
        pages.at(id).write(data);
        if (!contains_id(mod_pages, id))
            mod_pages.push_back(id);
    }
    void flush_page(PageID id) // persists in-mem page to disk
    {
        if (!contains_id(mod_pages, id))
            throw std::out_of_range("Page not found");

        _disk_manager.write_page(id, pages.at(id));
        mod_pages.erase(mod_pages.find(id));
    }
    void flush_all_pages() // persists all in-mem pages to disk
    {
        while (!mod_pages.empty())
        {
            flush_page(mod_pages.back()); // also clears PageID from mod_pages
        }
    }

    Page& read_page(PageID id)
    {
        // check if page already loaded
        if (!contains_page(pages, id))
            pages.push_back(Page(id)); // load page if not yet loaded

        size_t index = find_page(id);
        if (!contains_id(mod_pages, id)) // don't overwrite dirty files
        {
            try
            {
                pages[index] = _disk_manager.read_page(id);
                return pages[index];
            }
            catch (const std::exception& e) // if read_page(id) throws an exception
            {
                std::cerr << e.what() << std::endl;
            }
        }
    }

    void free_page(PageID id)
    {
        // check if page is already free
        if (contains_id(free_pages, id))
            return;
        if (contains_id(mod_pages, id))
            flush_page(id);
        free_pages.push_back(id);
    }
};

#endif //CDB_PAGE_MANAGER_HPP