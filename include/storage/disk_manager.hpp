#ifndef CDB_DISK_MANAGER_HPP
#define CDB_DISK_MANAGER_HPP


#include <cstddef>
#include <array>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>

#include "page.hpp"

class DiskManager
{
private:
    bool exists_file(const std::filesystem::path& file_path)
    {
        return std::filesystem::exists(file_path);
    }
    std::filesystem::path _file_path;   // path to file
    std::fstream _file;                 // actual file

public:
    explicit DiskManager(const std::filesystem::path& file_path)
        : _file_path(file_path) {} // constructor
    ~DiskManager()
    {
        close_file();
    }                                               // destructor



    void create_file()
    {
        // check whether file exists
        if (exists_file(_file_path))
        {
            std::cerr << "File already exists " << _file_path << std::endl;
            return;
        }

        std::ofstream file(_file_path, std::ios::binary);

        // check if file is created
        if (!file.is_open())
        {
            throw std::runtime_error("Could not create file " + _file_path.string());
        }
    }
    void open_file()
    {
        // check whether file exists
        if (!exists_file(_file_path))
        {
            throw std::runtime_error("Could not open database file");
        }

        // check whether file is already open
        if (_file.is_open())
        {
            return;
        }

        _file.open(_file_path, std::ios::in | std::ios::out | std::ios::binary);

        if (!_file.is_open())
        {
            throw std::runtime_error("Could not open file " + _file_path.string());
        }
    }
    void close_file()
    {
        // check if file is already closed
        if (!_file.is_open())
            return;

        _file.close();
    }

    void write_page(PageID id, const Page& page)        // write a page at disk offset
    {
        // check if file is open
        if (!_file.is_open())
            throw std::runtime_error("file not open: " + _file_path.string());

        _file.clear(); // reset error flag
        const std::streamoff offset =
            static_cast<std::streamoff>(id) * static_cast<std::streamoff>(PAGE_SIZE);
        _file.seekp(offset, std::ios::beg);         // move write (put) pointer to disk offset

        // check if seekp failed
        if (!_file)
            throw std::runtime_error("failed to seekp to db page");

        _file.write(reinterpret_cast<const char*>(page.data()), PAGE_SIZE);
        // check if writing failed
        if (!_file)
            throw std::runtime_error("failed to write to db page");
    }
    Page read_page(PageID id)                      // read a page at disk offset
    {
        // check if file is open
        if (!_file.is_open())
            throw std::runtime_error("file not open: " + _file_path.string());

        Page page(id);

        _file.clear();  // reset error flag
        const std::streamoff offset = id * PAGE_SIZE;
        _file.seekg(offset, std::ios::beg);     // move read (get) pointer to disk offset

        // check if seekg failed
        if (!_file)
            throw std::runtime_error("failed to seek to db page");

        _file.read(reinterpret_cast<char*>(page.data()), PAGE_SIZE);
        // check if reading failed
        if (!_file)
            throw std::runtime_error("failed to read to db page");

        return page;
    }
};

#endif //CDB_DISK_MANAGER_HPP
