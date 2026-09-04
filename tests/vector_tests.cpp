#include <iostream>
#include "../include/vector.hpp"

int main()
{
    std::cout << "\n=== ERASE TEST 4: ONLY ELEMENT ===\n";

    Vector<int> v;

    v.push_back(42);

    v.erase(0);

    if (v.empty() && v.size() == 0)
    {
        std::cout << "PASS\n";
    }
    else
    {
        std::cout << "FAIL\n";
    }
}
