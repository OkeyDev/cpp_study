#include <iostream>
#include <string>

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

class FreightVehicle : public Vehicle {
private:
  double cargoCapacity;

public:
  FreightVehicle(std::string b, int max, double cargo)
      : Vehicle(b, max), cargoCapacity(cargo) {}

  void getStatus() const {
    Vehicle::getStatus();
    std::cout << cargoCapacity << " tons" << std::endl;
  }
};

int main() {
  auto vechicle = FreightVehicle("Kamaz", 200, 5);

  vechicle.getStatus();

  return 0;
}
