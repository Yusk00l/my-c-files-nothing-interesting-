#include <iostream>
#include <string>

class BankAccount {
public:
    std::string owner;
    double balance;

    BankAccount(std::string name, double startingBalance) {
        owner = name;
        balance = startingBalance;
    }

    void deposit(double amount) {
        // add amount to balance
        // print "Deposited: £X" 
        balance = balance + amount;
        std::cout << "Deposited: " << "£" << amount << std::endl;
    }

    void withdraw(double amount) {
        // if amount is more than balance, print "Insufficient funds"
        // otherwise subtract amount from balance
        // print "Withdrawn: £X"
        if (amount > balance) {std::cout << "Insufficient Balance\n";}
        else {balance = balance - amount;
              std::cout << "Withdrawn: £" << amount << std::endl;
             }
    }

    void checkBalance() {
        // print owner's name and current balance
        std::cout << "Owner: " << owner << std::endl;
        std::cout << "Balance = £" << balance << std::endl;
    }
};

int main() {  //all AI code below this.
    BankAccount account("SUFI", 100.0);

    std::string command;

    while (true) {
        std::cout << "Enter command (DEPOSIT / WITHDRAW / BALANCE / QUIT): ";
        std::cin >> command;

        if (command == "DEPOSIT") {
            double amount;
            std::cout << "Enter amount: ";
            std::cin >> amount;
            account.deposit(amount);
        }
        else if (command == "WITHDRAW") {
            double amount;
            std::cout << "Enter amount: ";
            std::cin >> amount;
            account.withdraw(amount);
        }
        else if (command == "BALANCE") account.checkBalance();
        else if (command == "QUIT")    break;
        else std::cout << "Unknown command" << std::endl;
    }

    return 0;
}