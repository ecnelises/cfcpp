/* cf-test
purpose = "Release all previously constructed elements if a sequence constructor exits via an exception."
clauses = ["hive.cons"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hive>
struct Item {
  static inline int live;
  Item() { ++live; }
  Item(const Item &) {
    if (live == 6)
      throw 42;
    ++live;
  }
  ~Item() { --live; }
};
int main() {
  Item i;
  try {
    std::hive<Item> h(9, i, std::hive_limits(2, 2));
    return 1;
  } catch (int n) {
    return Item::live == 1 ? n : 2;
  }
}
