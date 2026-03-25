#include <iostream>

class DispatchCenter {
public:
  static int totalVehiclesDispatched;
  static void report() { std::cout << totalVehiclesDispatched << std::endl; }
};

int DispatchCenter::totalVehiclesDispatched = 0;

class Vechicle {
public:
  Vechicle() { DispatchCenter::totalVehiclesDispatched += 1; }
};

int main() {
  DispatchCenter::report();
  auto v1 = Vechicle();
  auto v2 = Vechicle();
  DispatchCenter::report();

  return 0;
}
