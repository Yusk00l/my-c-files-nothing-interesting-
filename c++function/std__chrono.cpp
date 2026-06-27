#include <iostream>
#include <chrono>
#include <thread>

int main(){

    auto start = std::chrono::steady_clock::now(); 

    for (long int i = 0; i != 500000; i++)
    {
        std::cout << i << std::endl;
    }

    auto end = std::chrono::steady_clock::now();

    auto elapsed = end - start;

    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count(); //convert to Ms

    std::cout << ms << " MilliSeconds" << std::endl;

    return 0;
}