#include <algorithm>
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

  bool operator<(const Vehicle &vechicle) {
    return maxSpeed < vechicle.maxSpeed;
  }
};

int main() {
  std::vector<Vehicle> cars;

  for (int i = 0; i < 6; i++) {
    auto name = "Car " + std::to_string(i);
    cars.push_back(Vehicle(name, 400 - i * 30));
  }

  std::for_each(cars.begin(), cars.end(), [](Vehicle car) { car.getStatus(); });

  std::sort(cars.begin(), cars.end());

  std::cout << "AFTER SORT:" << std::endl;

  std::for_each(cars.begin(), cars.end(), [](Vehicle car) { car.getStatus(); });
}
