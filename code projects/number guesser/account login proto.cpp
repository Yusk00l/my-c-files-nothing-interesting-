#include <iostream>
#include <string>


int main() {

   std::cout << "Type you account details (username and password)\n";

   const std::string username = "yusif";
   const std::string Password = "khadir";

   std::string username_guess = "";
   std::string Password_guess = "";

   std::cout << "Username::  " ,std::cin >> username_guess;

   if (username != username_guess) 
   {
    std::cout << "WRONG PASSWORD";
   }
   else if (username == username_guess)
   {
    std::cout << "CORRECT";
   }


return 0;
}