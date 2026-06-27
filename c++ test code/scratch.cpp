#include <iostream>
#include <vector> // the libuary for the vector
#include <algorithm> //not used in the code below

int main () {

    int GG = 11; //random ass variable

    std::vector <int> v1 = {1,2,3,7};
    v1.push_back(10); //adds the number 10 to the vector
    

    std::cout << v1.capacity() << std::endl; //shows how much it can hold
    std::cout << v1.size() << std::endl;     //shows how much is in it
    std::cout << "back number::  " << v1.back() << std::endl;
    std::cout << "front number::  " << v1.front() << std::endl;
    v1.insert(v1.begin(),5); //inserts the number 5 at the beggining of the vector


    v1.shrink_to_fit(); //shrinks the capacity to the size
    std::cout << v1.capacity() << std::endl;
    std::cout << v1.size() << std::endl;
    std::cout << v1[0]; //shows the first number in the vector

    
  return 0;
}