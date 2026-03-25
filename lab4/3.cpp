#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class Vehicle {
private:
  std::string brand;
  int maxSpeed;
  int currentSpeed;

public:
  Vehicle(std::string b, int max) : brand(b), maxSpeed(max), currentSpeed(0) {}
  int getSpeed() { return maxSpeed; }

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
    std::cout << brand << " " << maxSpeed << " " << currentSpeed;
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
    std::cout << " " << cargoCapacity << " tons" << std::endl;
  }
};

class RoadSegment {
private:
  double length;
  int maxSpeed;

public:
  RoadSegment(double l, int max) : length(l), maxSpeed(max) {}

  // returens: time required to go through road
  double getRequiredTimeForVechicle(Vehicle *v) {
    auto speed = std::min(v->getSpeed(), maxSpeed);
    return length / speed;
  }
  double getPositionForVehicle(Vehicle *v, double time) {
    if (time > getRequiredTimeForVechicle(v))
      throw std::invalid_argument(
          "Provided time cannot be more than getRequiredTimeForVechicle");

    auto speed = std::min(v->getSpeed(), maxSpeed);
    return time * speed;
  }

  void print() { std::cout << "(" << length << ", " << maxSpeed << ")"; }
};

struct VehiclePosition {
  Vehicle *vehicle;
  RoadSegment *road;
  double position;

  VehiclePosition(Vehicle *v, RoadSegment *r, double p)
      : vehicle(v), road(r), position(p) {}

  void print() const {
    std::cout << "Vechicle ";
    vehicle->getStatus();
    std::cout << " at road ";
    road->print();
    std::cout << " on the distance " << position << std::endl;
  }
};

class TrafficFlow {
private:
  std::vector<std::unique_ptr<RoadSegment>> roads;
  std::vector<std::unique_ptr<Vehicle>> vehicles;

  auto simulateVehicle(Vehicle *vehicle, double timeStamp) {
    //  Предположим что это круговая дорога, где сегменты соединены по кругу

    RoadSegment *road = nullptr;
    double position = 0;
    while (timeStamp > 0) {
      for (int i = 0; i < roads.size(); i++) {
        auto requiredTime = roads[i]->getRequiredTimeForVechicle(vehicle);
        if (timeStamp - requiredTime < 0) {
          road = roads[i].get();
          position = road->getPositionForVehicle(vehicle, timeStamp);
          timeStamp -= requiredTime;
          break;
        }
        timeStamp -= requiredTime;
      }
    }

    return std::make_unique<VehiclePosition>(vehicle, road, position);
  }

public:
  void addRoad(std::unique_ptr<RoadSegment> road) {
    roads.push_back(std::move(road));
  }
  void addVehicle(std::unique_ptr<Vehicle> vehicle) {
    vehicles.push_back(std::move(vehicle));
  }

  // timeStamp: time in hours
  auto simulate(double timeStamp) {
    if (timeStamp <= 0)
      throw std::invalid_argument("Timestamp can't be less than 0");
    if (roads.size() == 0)
      throw std::runtime_error(
          "You shoud provide Roads before using simulate() method");

    auto positions = std::vector<std::unique_ptr<VehiclePosition>>();
    for (int i = 0; i < vehicles.size(); i++) {
      auto sim = simulateVehicle(vehicles[i].get(), timeStamp);
      positions.push_back(std::move(sim));
    }

    return positions;
  }
};

int main() {
  auto flow = TrafficFlow();
  flow.addRoad(std::make_unique<RoadSegment>(40, 20));
  flow.addRoad(std::make_unique<RoadSegment>(30, 20));
  auto car = std::make_unique<Vehicle>("Car", 20);
  car->accelerate(20);
  flow.addVehicle(std::move(car));
  auto result = flow.simulate(4);

  for (int i = 0; i < result.size(); i++) {
    result[i]->print();
  }
}
