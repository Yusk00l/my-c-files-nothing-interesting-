#include <iostream>
#include <string>

int main () {

   while (true) {
      std::string username;
      std::string password;

      std::cout << "Enter username: ";
      std::cin >> username;

      std::cout << "Enter password: ";
      std::cin >> password;

      if (username == "admin" && password == "password123") {
         std::cout << "Login successful!" << std::endl;
         break;
      } else {
         std::cout << "Invalid username or password. Please try again." << std::endl;
      }
   } 
   return 0;

}