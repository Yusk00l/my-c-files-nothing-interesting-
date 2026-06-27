#include <iostream>
#include <thread>
#include <chrono>

int main() {

    auto start = std::chrono::steady_clock::now();

    for (int i = 0; i != 5; i++)
    {
        std::cout << i << std::endl;

        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    auto end = std::chrono::steady_clock::now();

    auto TUC = end - start;

    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(TUC).count();

    std::cout << ms << " Milliseconds" << std::endl;

    return 0;
}