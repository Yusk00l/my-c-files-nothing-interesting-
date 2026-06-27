#include <iostream>
#include <string>r

class vehical {
    private:

    int speed = 0;
    const int max_speed = 100;

    public:

    void drive(int S) {

        speed = S;
        if (speed > max_speed)
        {
            speed = 100;
        }
        else if (speed > 0)
        {
            speed = 0;
        }

    }

    void check() {

        std::cout << "Speed is " << speed << std::endl;
    }
};

int main () {

    vehical car1;
    vehical car2;
    int Speed;
    std::string choice;

    while(true) {

        std::cout << "Choose a choice. drive1 / check1 / drive2 / check2 / quit\n";
        std::cin >> choice;

        if (choice == "drive1")
        {
            std::cout << "What speed: ";
            std::cin >> Speed;
            car1.drive(Speed);
        }

        else if (choice == "check1")
        {
            car1.check();
        }

        else if (choice == "drive2")
        {
            std::cout << "What speed: ";
            std::cin >> Speed;
            car2.drive(Speed);
        }

        else if (choice == "check2")
        {
            car2.check();
        }

        else if (choice == "quit")
        {
            break;
        }

    } //end of while statement


    return 0;
}
