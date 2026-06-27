#include <iostream>
#include <map>
#include <memory>
#include <string>


int main() {

    
    std::map<std::string, double> Sensor;

    Sensor["Ultrasonic"] = 144;
    Sensor["Lidar"] = 200;
    Sensor["PhotoSensor"] = 120;

    for (auto& [key, value] : Sensor) 
    { 
        std::cout << key << " has a reading of " << value << std::endl;
    }

    std::string nameI;
    double readingI;
    std::string choice;

    std::cout << "DO you want to update a Sensor readings\nEnter no\nEnter yes\n";
    std::cin >> choice;

    if (choice == "no") 
    {
        return 0;
    }

    std::cout << "\nEnter name\n";
    std::cin >> nameI;

    if (Sensor.count(nameI)) // if 1(true) code will run
    {
        std::cout << "Enter the reading\n";
        std::cin >> readingI;

        Sensor[nameI] = readingI;
    }
    else {std::cout << "NO name found" << std::endl;}

    for(auto& [key, value] : Sensor)
    {
        std::cout << key << " -> " << value << std::endl;
    }

    

    return 0;
}