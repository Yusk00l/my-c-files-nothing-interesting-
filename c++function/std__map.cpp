#include <iostream>
#include <map>
#include <memory>

 //ai coded.  Example

int main() {

    

    std::map<std::string, int> scores;
//           ^ key type     ^ value type

    scores["alice"] = 95;
    scores["bob"]   = 82;
    scores.insert({"charlie", 78});

    std::cout << scores["alice"];     // 95

    // Safe access (won't crash if key missing):
    if (scores.count("dave")) {
        std::cout << scores["dave"];
    } else {
        std::cout << "Not found!";
    }

    for (auto& [key, value] : scores) {
    std::cout << key << " → " << value << "\n";
    }

    scores.erase("bob");


    return 0;
}