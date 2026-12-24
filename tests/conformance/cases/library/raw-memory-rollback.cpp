/* cf-test
purpose = "Destroy only initialized elements if construction throws and allow reuse."
clauses = ["uninitialized.construct.default", "uninitialized.construct.value", "uninitialized.fill", "specialized.algorithms"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
struct Item {
  static inline int alive;
  static inline int limit;
  Item() {
    if (alive == limit)
      throw 19;
    ++alive;
  }
  Item(const Item &) {
    if (alive == limit)
      throw 23;
    ++alive;
  }
  ~Item() { --alive; }
};
int main() {
  auto p = std::allocator<Item>{}.allocate(7);
  int n = 0;
  Item::limit = 3;
  try {
    std::ranges::uninitialized_default_construct(p, p + 7);
  } catch (int i) {
    n += i;
  }
  if (Item::alive)
    return 1;
  {
    Item ref;
    try {
      std::uninitialized_fill_n(p, 7, ref);
    } catch (int i) {
      n += i;
    }
    if (Item::alive != 1)
      return 2;
  }
  Item::limit = 8;
  std::uninitialized_value_construct(p, p + 7);
  if (Item::alive != 7)
    return 3;
  std::ranges::destroy_n(p, 7);
  std::allocator<Item>{}.deallocate(p, 7);
  return Item::alive ? 4 : n;
}
