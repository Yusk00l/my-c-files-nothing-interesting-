#include <iostream>
#include <string>
#include <vector>

class tempreture {
    private:

    double temperature = 0.0;
    double change;
    double total = 0;

    public:

    std::vector<double> readings;
    std::string temp_input;

    void checkTemperature() {
        std::cout << "Temperature = " << temperature << std::endl;
    }

    void average() {

    for (double temp : readings) {
    total += temp;
    }
       double average =  total / readings.size();
       std::cout << "Average temperature = " << average << std::endl;
    }


};

int main () {

    tempreture temp;
    double number;
    std::string command;

    while (true) {

        std::cout << "Type a command. add / check / average\n";
        std::cin >> command;

    if (command == "add") {
    std::cout << "Enter Temperature: ";
    std::cin >> number;
    temp.readings.push_back(number);
     } //end of if statement

     else if (command == "check")
     {
        temp.checkTemperature();
     }

     else if (command == "average")
     {
        temp.average();
     }

     else if (command == "admin")
     {
        for (size_t i = 0; i < temp.readings.size(); ++i) 
        {
            std::cout << "Stored in vector: " << temp.readings[i] << " ";
        }
        std::cout << "Size = " << temp.readings.size() << std::endl;
        std::cout << "capacity = " << temp.readings.capacity();
     }

    } // end of while statment
    return 0;
}    