#include <iostream>


int main() {

    int x = 10;
    int y = 20;
    bool run = true;
    std::string choice;
    int value;

    while (run) {

        std::cout << "Type in a value for x or y type -1 to stop or false\n";
        std::cin >> choice;
        //std::cin >> run;


        if (choice == "-1")
        {
            break;
        }
        else if (choice == "false")
        {
            break;
        }

        else if ((((((((((((((((choice == "x"))))))))))))))))
        {
             int value;
            std::cin >> value;
            x = value;
            
        }
        else if ((choice == "y"))
        {
             int value;
            std::cin >> value;
            y = value;
        }
        else {std::cout << "U ARE Great\n";}

        
    }

    std::cout << "(" << x << "," << y << ")";
    return 0;
}

class welcome{
    public:

    int x;


};