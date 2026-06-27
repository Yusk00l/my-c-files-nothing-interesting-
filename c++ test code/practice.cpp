#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>

int main () {

    srand(time(0));

    int computer_choice = rand() % 100 + 1;
    int user_choice;

    std::cin >> user_choice;

    if (user_choice < computer_choice)
    {
        std::cout << "computer wins\n";
    }
    else if (computer_choice < user_choice)
    {
        std::cout << "You win!!\n";
    }
    std::cout << "computer choice: " << computer_choice << std::endl;
    std::cout << "Your choice was: " << user_choice << std::endl;
    
    
    
    return 0;
}


