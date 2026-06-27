#include <iostream>
#include <string>

class passport {
    private:

    const std::string name = "Yusif_Khadir";
    const int age = 14;
    const std::string DateOfBirth = "14/01/2012";
    bool login = false;

    public:

    std::string name_login;
    int age_login;
    std::string DateOfBirth_login;
    bool pass = false;


    void sign_in() {
        if(name == name_login && age == age_login && DateOfBirth == DateOfBirth_login)
        {
            login = true;
        }
    }

    void login_check() {

        if (login == false)
        {
            std::cout << "Login Failed\n";
        }

        else if (login == true)
        {
            std::cout << "Login succeded\n";
            pass = true;
        }

    }

    void skip() {
        login = true;
    }


};

int main() {

    passport flight;
        
    
    std::cout << "Type in your full name\n";
    std::cin >> flight.name_login;

    std::cout << "Type in your age\n";
    std::cin >> flight.age_login;

    std::cout << "Type in your Birthdate\n";
    std::cin >> flight.DateOfBirth_login;

    flight.sign_in();

    flight.login_check();



    if (flight.pass == false)
    {
        return 10;
    }

    std::cout << "WELCOME" << std::endl;

    std::string choice;

    std::cout << "Choose the flight you want to go on.\n";
    std::cout << " UK.\n Egypt.\n USA.\n Mexico.\n Turkey.\n";
    std::cin >> choice;

    if (choice == "Egypt")
    {
        std::cout << "Flight in 40 Minutes\n";
        std::cout << "Flight Time: 6 hours\n";
        std::cout << "Go to Gate: C\n";
    }

    else if (choice == "UK")
    {
        std::cout << "Flight in 2 Hours\n";
        std::cout << "FLight Time: 2.5 Hours\n";
        std::cout << "Go to Gate: A\n";
    }

    else if (choice == "USA")
    {
        std::cout << "Flight in 10 Minutes\n";
        std::cout << "";
    }
    

    return 0;
}