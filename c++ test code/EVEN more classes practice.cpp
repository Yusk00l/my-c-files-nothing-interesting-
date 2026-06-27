#include <iostream>
#include <string>

class number {
    public:
    int x;
    int y;
    
    std::string choice;

    void increase(number value) {

    

    } //end of function
};

int main () {

    number value;
    std::string choice;
    

    std::cout << "Type (increase y/x) or (decrease x/y) to change the value\n";
     std::cin >> choice;

     if (choice == "increase y")
     {
        value.increase();
     }

    return 0;
}