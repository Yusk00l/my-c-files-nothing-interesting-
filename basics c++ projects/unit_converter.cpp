#include <iostream>
#include <string>

int main () {

    int choice;
    double Value;


    std::cout << "Type the unit you want to convert\n 1.Miles-> Km\n 2.Kg->Lbs\n";
    std::cin >> choice;
    std::cout << "Enter the value you want to convert\n";
    std::cin >> Value; 

    switch(choice) {

        case 1:
        Value = Value * 1.60934;
        break;

        case 2:
        Value = Value * 2.20462;
        break;

    }

    if (choice == 1)
    {
        std::cout << Value << " Km" << std::endl;
    }

    else if (choice == 2)
    {
        std::cout << Value << " Lbs" << std::endl;
    }

    else {std::cout << "ERROR";}

    return 0;
}