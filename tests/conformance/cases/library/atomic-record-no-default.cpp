/* cf-test
purpose = "Exchange a class that lacks a default constructor."
clauses = ["atomics.types.generic", "atomics.nonmembers"]
mode = "run"
result = 42
*/
#include <atomic>
struct Item {
  int n;
  explicit Item(int value) : n(value) {}
};
int main() {
  std::atomic<Item> a(Item(1));
  if (a.is_lock_free() != decltype(a)::is_always_lock_free)
    return 1;
  Item b = std::atomic_exchange(&a, Item(42));
  return b.n == 1 ? std::atomic_load(&a).n : 2;
}
