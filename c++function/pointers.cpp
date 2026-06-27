#include <iostream>
#include <memory>
#include <string>

// Pointers, References, Smart pointers

    struct Sensor {
    std::string name;
    int reading;
    };

    void updateReading(Sensor& s,int newRD) {

        s.reading = newRD;
    };

    void printSensor(const Sensor& s) {

        std::cout << s.name << std::endl;
        std::cout << s.reading << std::endl;

    };


int main() {
    
    //ULTRASONIC Sens

    std::unique_ptr<Sensor> sensor = std::make_unique<Sensor>(); //make_unique is SMART POINTER

    sensor->name = "ultrasonic";
    sensor->reading = 45;
    
    updateReading(*sensor,23);
    printSensor(*sensor);

    // LIDAR Sensor

    std::shared_ptr<Sensor> lidar = std::make_unique<Sensor>();
    lidar->name = "Lidar";
    lidar->reading = 120;

    std::shared_ptr<Sensor> Backup = lidar;
    Backup->reading = 80;

    printSensor(*lidar);

    return 0;
}