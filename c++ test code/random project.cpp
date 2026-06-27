#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

int main() {
    srand(time(0));

    // 1. Make a vector of words to choose from
    std::vector<std::string> words = {"apple", "banana"}; // add more!

    // 2. Pick a random word from the vector
    std::string secretWord = // TODO: pick a random word

    // 3. Track lives
    int lives = 6;

    // 4. Track guessed letters
    std::vector<char> guessed;

    // 5. Game loop
    while (lives > 0) {
        // TODO: display the blanks (loop through secretWord)

        // TODO: ask the player to guess a letter

        // TODO: check if the letter is in secretWord

        // TODO: if wrong, subtract a life

        // TODO: if all letters revealed, break out and win
    }

    // TODO: print win or lose message

    return 0;
}