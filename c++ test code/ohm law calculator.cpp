#include <iostream>


int main () {


    int input;
    //ohms law
    double voltage; // V = I X R
    double current; // I = V/R
    double resistance; // R = V/I

    while(true) {

    std::cout << "what do you want to work out\n 1.voltage\n 2.current\n 3.resistance\n 4.to stop\n"; 
    std::cin >> input;


    if (input == 1)
    {
        std::cout << "Current: ";
        std::cin >> current;

        std::cout << "Resistance: ";
        std::cin >> resistance;

        double V = current * resistance;

        std::cout << "Voltage = " << V << std::endl; 
    }
    else if (input == 2)
    {
        std::cout << "voltage: ";
        std::cin >> voltage;

        std::cout << "resistance: ";
        std::cin >> resistance;

        double I = voltage / resistance;

        std::cout << "Current = " << I << std::endl;
    }
    else if (input == 3)
    {
        std::cout << "Voltage: ";
        std::cin >> voltage;

        std::cout << "Current: ";
        std::cin >> current;

        double R = voltage / current;

        std::cout << "Resistance = " << R << std::endl;
    }
    else if (input == 4)
    {
        break;
    }

    else 
    {
    std::cout << "Invalid option, please try again.\n";
    }

    } // end of while loop

 //shit number
    return 0;
} //beutifull number(69)