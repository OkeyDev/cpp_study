#include <iostream>
#include <string>
#include <vector>

class Vehicle {
private:
  std::string brand;
  int maxSpeed;
  int currentSpeed;

public:
  Vehicle(std::string b, int max) : brand(b), maxSpeed(max), currentSpeed(0) {}

  void accelerate(int increment) {
    if (currentSpeed + increment <= maxSpeed) {
      currentSpeed += increment;
    } else {
      currentSpeed = maxSpeed;
    }
  }

  void brake(int decrement) {
    if (currentSpeed - decrement >= 0) {
      currentSpeed -= decrement;
    } else {
      currentSpeed = 0;
    }
  }

  void getStatus() const {
    std::cout << brand << " " << maxSpeed << " " << currentSpeed << std::endl;
  }
};

int main() {
  std::vector<Vehicle> vehicles;
  vehicles.push_back(Vehicle("Toyota", 180));
  vehicles.push_back(Vehicle("BMW", 250));
  vehicles.push_back(Vehicle("Ford", 200));
  vehicles.push_back(Vehicle("Tesla", 220));
  vehicles.push_back(Vehicle("Honda", 190));

  for (int i = 0; i < vehicles.size(); i++) {
    vehicles[i].accelerate(i * 20 + 20);
  }

  vehicles[1].brake(50);
  vehicles[3].brake(100);
  vehicles[4].brake(20);

  for (int i = 0; i < vehicles.size(); i++) {
    vehicles[i].getStatus();
  }

  return 0;
}
