#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

template <typename T> class Warehouse {
private:
  std::vector<T> items;

public:
  void addItem(const T &item) { items.push_back(item); }
  T getItem(int index) {
    if (index > items.size())
      throw std::runtime_error("Out of range");
    return items[index];
  }
  int getTotalItems() { return items.size(); }
};

int main() {
  auto w1 = Warehouse<int>();

  w1.addItem(1);
  w1.addItem(2);
  std::cout << "Item: " << w1.getItem(0) << std::endl;
  std::cout << w1.getTotalItems() << std::endl;

  auto w2 = Warehouse<std::string>();
  w2.addItem("Item 1");
  w2.addItem("Item 2");
  w2.addItem("Item 3");
  std::cout << "Item: " << w2.getItem(1) << std::endl;
  std::cout << w2.getTotalItems() << std::endl;

  return 0;
}
