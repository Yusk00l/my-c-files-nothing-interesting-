#include <iostream>
#include <thread>
#include <chrono>

int main () {

    int timer;
    int stop;

    std::cout << "Type how long you want the timer to be (seconds): ";
    std::cin >> timer;


    while (timer != -10)
    {
        std::cout << timer-- << std::endl; // Prints then subtracts 1
        std::this_thread::sleep_for(std::chrono::seconds(1));

          if (timer == 0)
        {
            std::cout << "!!TIMES UP!! (press 0 to stop): \n";
            std::cin >> stop; 
            if (stop == 0)
            {
                break;
            }
            else if (stop != 0)
            {
                std::cout << timer << ", " << stop << std::endl;

            }
        } 
    }

       
    
return 0;

}