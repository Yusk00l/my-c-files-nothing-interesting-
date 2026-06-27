#include <iostream>
#include <cstdlib>
#include <ctime>

int main() {

    srand(time(0));
    int computerChoice = rand() % 3 + 1;

    // 1 = Rock
    // 2 = Paper
    // 3 = Scissors

    std::cout << "Enter 1 for Rock, 2 for Paper, 3 for Scissors: ";
    int playerChoice;
    std::cin >> playerChoice;


      if (playerChoice == computerChoice) 
      {
    std::cout << "Its a Tie!\n";
      }

 //player win condition
      else if (playerChoice == 1 && computerChoice == 3) 
      {
    std::cout << "You Win! Rock beats Scissors\n";
      }

      else if (playerChoice == 3 && computerChoice == 2) 
      {
        std::cout << "You win!!\n";
      }

      else if (playerChoice == 2 && computerChoice == 1) 
      {
        std::cout << "You win!!\n";
      }
 //computer win condition

     if (computerChoice == 1 && playerChoice == 3)
    {
        std::cout << "You lose\n";
    }

    else if (computerChoice == 3 && playerChoice == 2)
    {
        std::cout << "You lose\n";
    }

    else if (computerChoice == 2 && playerChoice == 1)
    {
        std::cout << "You lose\n";
    }


    
    return 0;
}
