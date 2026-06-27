#include  <iostream> 
#include <string> 

class motor {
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
        else if (speed < 0)
        {
            speed = 0;
        }
    }

    void check_speed() {

        std::cout << "Current Speed: " << speed << " Mph" << std::endl;
    }
    
};

int main() {

    motor wheel;
    std::string choice;

    while(true ) {

    std::cout << "Type a command. drive / check / quit\n";
    std::cin >> choice;

    if (choice == "drive") 
    {
        std::cout << "Type in the speed you want(max 100 Mph)\n";
        int Spd;
        std::cin >> Spd;
        wheel.drive(Spd);

    }


    else if (choice == "check")
    {
        wheel.check_speed();
    }
    else if (choice == "quit")
    {
        break;
    }
    else {std::cout << "Try again\n";}


    } // end of while statement


    return 0;
}

//had to make it 69