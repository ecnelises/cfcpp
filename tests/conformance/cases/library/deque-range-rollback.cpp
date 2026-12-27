/* cf-test
purpose = "Keep deque iterators after a throwing conversion at either end across multiple table changes."
clauses = ["deque.modifiers"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <deque>
struct Item {
  static inline int alive = 0;
  int n;
  Item(int x) : n(x) {
    if (x < 0)
      throw 7;
    ++alive;
  }
  Item(const Item &rhs) : n(rhs.n) { ++alive; }
  Item(Item &&rhs) noexcept : n(rhs.n) { ++alive; }
  ~Item() { --alive; }
};
int main() {
  int values[400]{};
  {
    std::deque<Item> d;
    d.emplace_back(17);
    d.emplace_front(25);
    auto first = d.begin();
    auto last = d.end();
    auto ptr = &d.back();
    values[399] = -1;
    try {
      d.append_range(values);
      return 1;
    } catch (int e) {
      if (e != 7 || Item::alive != 2 || d.size() != 2)
        return 2;
      if (d.begin() != first || d.end() != last || &d.back() != ptr)
        return 3;
    }
    values[399] = 0;
    values[0] = -1;
    try {
      d.prepend_range(values);
      return 4;
    } catch (int e) {
      if (e != 7 || Item::alive != 2 || d.size() != 2)
        return 5;
      if (d.begin() != first || d.end() != last || &d.back() != ptr)
        return 6;
    }
    if (first->n + (last - 1)->n != 42)
      return 7;
    values[0] = 1;
    d.prepend_range(values);
    d.append_range(values);
    if (d.size() != 802 || d[400].n != 25 || d[401].n != 17 ||
        &d[401] != ptr || d.front().n != 1 || Item::alive != 802)
      return 8;
  }
  return Item::alive ? 9 : 42;
}
