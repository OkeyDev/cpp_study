
#include <iostream>
#include <stdexcept>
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

  virtual void getStatus() const {
    std::cout << brand << " " << maxSpeed << " " << currentSpeed << std::endl;
  }
};

class FreightVehicle : public Vehicle {
private:
  double cargoCapacity;

public:
  FreightVehicle(std::string b, int max, double cargo)
      : Vehicle(b, max), cargoCapacity(cargo) {}

  double getCargoCapacity() { return cargoCapacity; }

  void getStatus() const {
    Vehicle::getStatus();
    std::cout << cargoCapacity << " tons" << std::endl;
  }
};

class LogisticsOrder {
private:
  int weight;

public:
  LogisticsOrder(int w) : weight(w) {}
  void assignVehicle(FreightVehicle &v) {

    if (weight <= 0)
      throw std::invalid_argument("Weight shoud be more than 0");
    if (weight >= v.getCargoCapacity())
      throw std::invalid_argument("Weight can't be more than cargoCapacity");
  }
};

int main() {
  auto order = LogisticsOrder(100);
  auto v = FreightVehicle("Truck", 200, 10);
  try {
    order.assignVehicle(v);
  } catch (const std::invalid_argument e) {
    std::cout << "Oh no! Error: " << e.what() << std::endl;
  }
}
