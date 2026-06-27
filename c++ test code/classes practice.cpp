#include <iostream> //battery project
#include <string>

class battery {
 public:
 double level;

 void charge(double amount) {
    
    level = level + amount;
    if (level > 100) {level = 100;}

 }


 void drain(double amount) {

    level = level - amount;
    if (level < 0) {level = 0;}
 }

 void checklevel() {

    std::cout << "Battery Level = " << level << "%" << std::endl;
 }

};

int main () {

    battery mybattery;
    mybattery.level = 100;
   

    std::string command;

    while (true) {

        std::cout << "Enter a command- (CHARGE / DRAIN / CHECKLEVEL / QUIT)\n";
        std::cin >> command;

        if (command == "CHARGE")
        {
            double amount;
            std::cout << "Enter amount of charge: ";
            std::cin >> amount;
            mybattery.charge(amount);
        }

        else if (command == "DRAIN")
        {
            double amount;
            std::cout << "Enter amount to drain: ";
            std::cin >> amount;
            mybattery.drain(amount);
        }

        else if (command == "CHECKLEVEL")
        {
            mybattery.checklevel();
        }

        else if (command == "QUIT") {break;}

        else {std::cout << "UNKNOWN COMMAND\n";}
   
}
    return 0;
}