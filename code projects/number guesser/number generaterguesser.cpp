#include <iostream>
#include <cstdlib>
#include <ctime>

int main() {
    srand(time(0)); // seeds the random number generator
    int secret = rand() % 100 + 1; // picks a number 1–100
    int guess = 0;
    int attempts = 0;

    std::cout << "Guess the number (1-100)!\n";

    while (guess != secret) {
        std::cout << "Your guess: ";
        std::cin >> guess;
        attempts++;

        if (guess < secret) {
            std::cout << "Too low!\n";
        } else if (guess > secret) {
            std::cout << "Too high!\n";
        } else {
            std::cout << "Correct! You got it in " << attempts << " attempts.\n";
        }
    }

    return 0;
}

