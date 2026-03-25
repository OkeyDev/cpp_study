#include <iostream>
#include <string>

class PublicTransport {
private:
  int routerNumber;
  int passengerCapacity;
  PublicTransport(int num, int capacity)
      : routerNumber(num), passengerCapacity(capacity) {}
};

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

class Bus : public PublicTransport, public Vehicle {
private:
  int fuelType;
};

class Tram : public PublicTransport {
private:
  int electricLineVoltage;
};
