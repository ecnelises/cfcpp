/* cf-test
purpose = "Retry a failed copy into the result storage."
clauses = ["futures.promise", "futures.unique.future"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
struct Item {
  int n;
  Item(int v) : n(v) {}
  Item(const Item &o) : n(o.n) {
    if (n == 0)
      throw 3;
  }
  Item(Item &&) = default;
};
int main() {
  std::promise<Item> p;
  auto f = p.get_future();
  Item bad(0), good(42);
  try {
    p.set_value(bad);
  } catch (int n) {
    if (n != 3)
      return 1;
  }
  p.set_value(good);
  return f.get().n;
}
