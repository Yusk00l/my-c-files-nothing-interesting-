#include <iostream>

int main () {

  int day;

   while (true) 
  {

  std::cout << "\nType in a number 1-4\n";
  std::cin >> day;

 if (day == 0)
 {
    break;
 }

  switch (day){

    case 1:
    std::cout << "Spring";
    break;

    case 2:
    std::cout << "Summer";
    break;

    case 3:
    std::cout << "Autumn";
    break;

    case 4:
    std::cout << "Winter";
    break;

    default:
    std::cout << "UNKNOWN DAY";
    break;
    

  }
    }



    return 0;
}