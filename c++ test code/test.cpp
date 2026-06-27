#include <iostream>
#include <vector>
#include <algorithm>

int main () {

    std::vector<std::vector<int>> table = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    std::cout << "size:" << table.size() << std::endl;
    std::cout << "capacity: " << table.capacity() << std::endl;
    std::cout << table << std::endl;

    

    return 0;
}