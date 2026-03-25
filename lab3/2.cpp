#include <iostream>
#include <memory>
#include <string>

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

class Route {
private:
  std::string startPoint;
  std::string endPoint;
  int length;

public:
  Route(std::string start, std::string end, int len)
      : startPoint(start), endPoint(end), length(len) {}
  int getDistance() const { return length; }
  void printInfo() const {
    std::cout << startPoint << " " << endPoint << " " << length << std::endl;
  }
};

class AssignedRoute {
private:
  Route route;
  std::unique_ptr<TransportUnit> unit;

public:
  AssignedRoute(Route route, std::unique_ptr<TransportUnit> unit)
      : route(route), unit(std::move(unit)) {}

  double calculateTotalCost() {
    auto distance = route.getDistance();
    return unit->calculateToll(distance);
  }
};

int main() {
  auto route = AssignedRoute(Route("A", "B", 1000), std::make_unique<Car>());

  std::cout << route.calculateTotalCost() << std::endl;

  return 0;
}
