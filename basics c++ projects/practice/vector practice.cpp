#include <iostream>
#include <vector>

int main () {

    std::vector<int> numbers = {};
    int input;

    while (true)
    {

    std::cout << "Type in numbers you want to store -1 to stop: ";
    std::cin >> input;

     if (input == -1)
    {
        break;
    }

    numbers.push_back(input);

    } //end of while statement

    for (int n : numbers) 
    {
    std::cout << n << "\n";
    }

    return 0;
}