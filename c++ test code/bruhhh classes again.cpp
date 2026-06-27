#include <iostream>

class Player {
private:
    int health;          // outsiders can't touch this

public:
    Player() {
        health = 100;    // constructor sets it at start
    }

    void takeDamage(int damage) {
        health -= damage;  // public method, but freely uses health
    }

    int getHealth() {
        return health;     // lets outsiders READ it (but not change it directly)
    }
};

int main() {
    Player p;
    std::cout << p.getHealth() << "\n";  // 100
    p.takeDamage(30);
    std::cout << p.getHealth() << "\n";  // 70
}