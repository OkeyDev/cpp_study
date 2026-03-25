#include <iostream>

class TransportUnit {
public:
  virtual double calculateToll(double distance) const = 0;
};

class Car : public TransportUnit {
public:
  double calculateToll(double distance) const override {
    return distance * 0.1;
  }
};

class Truck : public TransportUnit {
public:
  double calculateToll(double distance) const override {
    return distance * 0.3 + 5.0;
  }
};

int main() {
  TransportUnit *units[2];
  auto car = Car();
  auto truck = Truck();
  units[0] = &car;
  units[1] = &truck;

  for (int i = 0; i < 2; i++) {
    std::cout << units[i]->calculateToll(100) << std::endl;
  }

  return 0;
}
