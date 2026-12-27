/* cf-test
purpose = "A failed conversion while growing a vector from sized and single-pass ranges preserves the original allocation and destroys the new prefix."
clauses = ["vector.modifiers"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202,__cpp_lib_generator = 202207}
*/
#include <vector>
#include <generator>
std::generator<int> failing() {
  for (int i = 0; i != 12; ++i) co_yield i;
  co_yield -1;
}
struct Item {
  static inline int live = 0;
  int value;
  Item(int n) : value(n) {
    if (n < 0) throw 7;
    ++live;
  }
  Item(const Item &x) : value(x.value) { ++live; }
  ~Item() { --live; }
};
int main() {
  std::vector<Item> v;
  v.emplace_back(40);
  auto before = v.data();
  auto capacity = v.capacity();
  int bad[] = {1, 2, -1};
  try {
    v.append_range(bad);
    return 1;
  } catch (int n) {
    if (n != 7 || v.size() != 1 || v.capacity() != capacity ||
        v.data() != before || Item::live != 1)
      return 2;
  }
  v.reserve(3);
  before = v.data();
  capacity = v.capacity();
  try {
    v.append_range(failing());
    return 4;
  } catch (int n) {
    if (n != 7 || v.size() != 1 || v.capacity() != capacity ||
        v.data() != before || Item::live != 1)
      return 5;
  }
  int good[] = {1, 1};
  v.append_range(good);
  if (Item::live != 3) return 3;
  return v[0].value + v[1].value + v[2].value;
}
