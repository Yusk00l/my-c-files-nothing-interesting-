#include <iostream>
#include <string>

class player {
    private:

    std::string name = "NULL";
    int health;
    int attack_power;
    int level;

    public:

    player() {
        name = "SUFI";
        health = 100;
        attack_power = 10;
        level = 1;
    }

    void getname() {
        std::cout << name << std::endl;;
    }

    void gethealth() {
        std::cout << health << std::endl;
    }

    void getlevel() {
        std::cout << level << std::endl;
    }

    void TakeDamage(int D) {

        health = health - D;
        if (health < 0) {health = 0;}
    }

    void levelUp() {
        level = level + 1;
        attack_power = attack_power + 5;
        health = 100;
    }

    void DisplayStats() {
        std::cout << "name: " << name << std::endl;
        std::cout << "Health = " << health << std::endl;
        std::cout << "Level: " << level << std::endl;
        std::cout << "Attack Power = " << attack_power << std::endl;
    }

};

    int main() {

        srand(time(0)); 

        player person;
        player person2;
        std::string choice;

        while (true) {

        std::cout << "\nEnter a command. name / health / level / summary / quit.\n";
        std::cin >> choice;

        if (choice == "name")
        {
            person.getname();
        }

        else if (choice == "health")
        {
            person.gethealth();
        }

        else if (choice == "level")
        {
            person.getlevel();
        }

        else if (choice == "summary")
        {
            person.DisplayStats();
        }

        else if (choice == "quit")
        {
            break;
        }

        else {std::cout << "TRY AGAIN\n\n";}


    } //end of while statement
        return 0;
    }
