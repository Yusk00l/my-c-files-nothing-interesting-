#include <iostream>

int main () {

    //variables
    double number1;
    double number2;
    char operation;
    double result;

    while (true) 
    {


    std::cout << "---Type in your number---type 000 to stop---\n";

    std::cout << "1st number: ";
    std::cin >> number1;

    std::cout << "Type in the operater(+, -, *, /): ";
    std::cin >> operation;

    std::cout << "2nd number: ";
    std::cin >> number2;

    if (number1 == 000)
    {
        break;
    }
    
    //start of switch 0 

    switch (operation) {
    case '+':
        result = number1 + number2;
        std::cout << number1 << " + " << number2 << " = " << result << std::endl;
        break;

    case '-':
        result = number1 - number2;
        std::cout << number1 << " - " << number2 << " = " << result << std::endl;
        break;

    case '*':
        result = number1 * number2;
        std::cout << number1 << " * " << number2 << " = " << result << std::endl;
        break;

    case '/':
    if (number2 ==0) { std::cout << "ERROR, cant divide by 0\n";} // if statement
        else {
        result = number1 / number2;
        std::cout << number1 << " / " << number2 << " = " << result << std::endl;
        break;
        } //end if else statement

    default:
        std::cout << "Error: Invalid operator!";
        break;
}
    }

    return 0;
}