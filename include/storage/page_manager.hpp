#ifndef CDB_PAGE_MANAGER_HPP
#define CDB_PAGE_MANAGER_HPP

#include <iostream>
#include <stdexcept>
#include "page.hpp"

template <typename PageID, typename Page>
class PageManager
{
public:
    Page read_page(PageID id);
    void write_page(PageID id, const Page& page);
    PageID allocate_page();
    void free_page(PageID id);
};

#endif //CDB_PAGE_MANAGER_HPP
