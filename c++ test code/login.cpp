#include <iostream>
#include <string>


int main () {

    std::string username = "yusif";
    std::string password = "yuskha";

    std::string username_input;
    std::string password_input;

    bool login = false;
    bool login_skip = false;

    std::cout << "---Type in username and password---or type 1 for user and password to skip it---\n";

    std::cout << "Username: ";
    std::cin >> username_input;

    std::cout << "Password: ";
    std::cin >> password_input;

    if (username_input == "1" && password_input == "1")
    {
        login_skip = true;
    }

    else if (username == username_input && password == password_input)
    {
        std::cout << "CORRECT\n";
        login = true;
    }
    else if (username != username_input)
    {
        std::cout << "Username incorrect!!\n";
    }
    else if (password != password_input)
    {
        std::cout << "Password incorrect\n";
    }
    else {std::cout << "Try again\n";}

    if (login)
    {
        std::cout << "You are in\n";
    }
    else
    {
        std::cout << "You are not in\n";
    }

    if (login_skip)
    {
        std::cout << "SKIPPED LOGIN\n" << login << std::endl;
    }
    
}