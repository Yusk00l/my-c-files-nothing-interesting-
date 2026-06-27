#include <iostream>
#include <vector>
#include <algorithm>

int main() {

    std::vector<int> scores;
    int input;

    std::cout << "Enter a score (-1 to stop): ";
    std::cin >> input;

    // your while loop here
   while (input != -1) 
   {
    scores.push_back (input);

    std::cout << "enter a score (-1 to stop): ";
    std::cin >> input;
   }

   if (input == -1)
   {
    std::cout << "number of scores == " << scores.size() << std::endl;
    
   }
    return 0;
}