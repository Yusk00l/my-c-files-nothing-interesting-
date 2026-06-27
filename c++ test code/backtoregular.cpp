#include <iostream> //done
#include <map>      //doe
#include <string>   //done
#include <vector>   //done
#include <chrono>   //done
#include <thread>   //done
#include <memory>   //done most

    struct detail {
        std::string name;
        int age;
    };

int main() {

    int count = 0;
    int x = 11;
    int y = 10;

    //---------------------

    int* Y = &y; //pointer

    std::cout << *Y << std::endl;

    // ---------------------

    int& X = x; //reference
    X = 576;

    // ---------------------

    std::cout << X << std::endl;

    //----------------------

    std::map<int, float> name ;  //dont rember how to do this


    //-----------------------

    std::vector<int> list = {10, 9, 9, 0, 9, 38};

    for (int i = 0; i < list.size();i++) {

        count += 1;

        std::cout << "Vector(" << count << ") " << list[i] << std::endl;
    }

    //-----------------

    std::unique_ptr<detail> person = std::make_unique<detail>(); //smart pointer
    person->name = "tim";
    person->age = 34;

    std::cout << person->name << std::endl;
    std::cout << person->age  << std::endl;

    int& ptr = person->age; //reference

    ptr = 10; 

    std::cout << person->name << std::endl;
    std::cout << person->age  << std::endl;

    //----------------

    auto start = std::chrono::steady_clock::now();

    for (long int i = 0;i < 111111;i++) {

       std::cout << "it has looped " << i << " Times" << std::endl;

        ;
    }

    auto end = std::chrono::steady_clock::now();

    auto elapsed = end - start;

    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count();
    auto seconds = std::chrono::duration_cast<std::chrono::seconds>(elapsed).count();

    std::cout << "It took " << ms << " Milliseconds for this loop to complete" << std::endl;
    std::cout << "OR in seconds it took: " << seconds << " Seconds" << std::endl;

    std::this_thread::sleep_for(std::chrono::seconds(10)); //pauses for 10 seconds

    //-------------
    std::cout << "\nNEXT\n\n";



    return 0;
}