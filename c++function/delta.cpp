#include <iostream>
#include <chrono>
#include <thread>

int main () {

    const int speed = 2; //  m/s
    double position = 0.0;

    auto previous = std::chrono::steady_clock::now();

    for (int i = 0; i != 10; i++)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));

        auto now = std::chrono::steady_clock::now();

        double dt = std::chrono::duration<double>(now - previous).count();

        previous = now;
        position += speed * dt;

    }
    
    std::cout << position << std::endl;


    return 0;
}