#include <iostream>
#include <string>

class Robot {
public:
    int x;
    int y;
    std::string direction;

    void move() {
        // if direction is "NORTH", increase y by 1
        if (direction == "NORTH")
        {
            y = y + 1;
            if (y > 4) { y = 4;}
        }
        // if direction is "SOUTH", decrease y by 1
        else if (direction == "SOUTH")
        {
            y = y - 1;
            if (y < 0) {y = 0;}  // stop at min
        }
        // if direction is "EAST",  increase x by 1
        else if (direction == "EAST")
        {
            x = x + 1;
            if (x > 4) {x = 4;}
        }
        // if direction is "WEST",  decrease x by 1
        else if (direction == "WEST")
        {
            x = x - 1;
            if (x < 0) {x = 0;}
        }
      
    }

    void turnLeft() {
        // NORTH -> WEST -> SOUTH -> EAST -> NORTH
        if (direction == "NORTH")
        {
            direction = "WEST";
        }
        else if (direction == "WEST")
        {
            direction = "SOUTH";
        }
        else if (direction == "SOUTH")
        {
            direction = "EAST";
        }
        else if (direction == "EAST")
        {
            direction = "NORTH";
        }
    }

    void turnRight() {
        // NORTH -> EAST -> SOUTH -> WEST -> NORTH
        if (direction == "NORTH")
        {
            direction = "EAST";
        }
        else if (direction == "EAST")
        {
            direction = "SOUTH";
        }
        else if (direction == "SOUTH")
        {
            direction = "WEST";
        }
        else if (direction == "WEST")
        {
            direction = "NORTH";
        }
    }

    void report() {
        std::cout << "Robot is at (" << x << ", " << y << ") facing " << direction << std::endl;
    }
};

int main() {  // all AI code below this
    Robot myRobot;
    myRobot.x = 0;
    myRobot.y = 0;
    myRobot.direction = "NORTH";

    std::string command;

    while (true) {
        std::cout << "Enter command: ";
        std::cin >> command;

        if (command == "MOVE")        myRobot.move();
        else if (command == "LEFT")   myRobot.turnLeft();
        else if (command == "RIGHT")  myRobot.turnRight();
        else if (command == "REPORT") myRobot.report();
        else if (command == "QUIT")   break;
        else std::cout << "Unknown command" << std::endl;
    }

    return 0;
}