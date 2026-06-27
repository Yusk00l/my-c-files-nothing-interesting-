#include <iostream>

int main () {


    double temperature;
    char unit;
    double output;

    std::cout << "---Type in your temperature to convert---\n";

    std::cout << "Temperature: ";
    std::cin >> temperature;

    std::cout << "Unit to convert to(C or F): ";
    std::cin >> unit;

    switch (unit) {

    case 'F': 
     output = (temperature - 32) * 5/9;
    std::cout << "temperature = " << output << "C" << std::endl;
    break;

    case 'C':
     output = (temperature * 9/5) + 32;
    std::cout << "Temperature = " << output << "F" << std::endl;
    break;

        default:
        std::cout << "ERROR, Try again\n";
        break;
    }

    return 0;
}