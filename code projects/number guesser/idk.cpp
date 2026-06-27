#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>

int main () {

    srand(time(0));
    int random = rand() % 100 + 1;
    int number = 0;
    std::string place_holder = "        \n";

    std::cout << random << place_holder << std::endl;
    std::cin >> number;

    std::cout << number;

     if (number == 67)
    {
        std::cout << "     BRO its 2026 stop saying 676767676767676767\n";
    } 

    else if(number > random)
    {
        std::cout << "    WOW WHAT A BEUTIFULL DAY777";
    }
    else if (random > number)
    {
        std::cout << "     DUMBASS idk what to do with coding";
    } 

    
   
    return 0;
}