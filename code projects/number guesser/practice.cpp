#include <iostream>
#include <cstdlib>
#include <ctime>

int main() {

  srand(time(0));
   int Secret = rand() % 100 + 1;
   int GUESS = 0;

while (GUESS != Secret) {
    std::cout << "Make a guess: ";
    std::cin >> GUESS;

    if (GUESS < Secret) {
        std::cout << "Too Low!\n";
    }
    else if (GUESS > Secret) {
        std::cout << "Too High!\n";
    }
    else {
        std::cout << "Correct!\n";
    }
}
    return 0;
}