#include <iostream>
#include <cstdlib>
#include <ctime>

int main () {

    srand(time(0));

    int secret = rand() % 100 + 1;
    int guess = 0;
    int attempts = 0;

    while (guess != secret) 
    {
        std::cout << "guess a number between 1-100: ";
        std::cin >> guess;
        attempts++;

        if (guess < secret) { std::cout << "Too Low!!\n";}

        else if (guess > secret) { std::cout << "Too High!!\n";}

        else {  std::cout << "!!Correct!!\n \nYou got it in: " << attempts << " attempts\n\n";}
       
        
        
        
    }
}