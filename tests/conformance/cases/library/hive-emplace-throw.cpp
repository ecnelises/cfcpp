/* cf-test
purpose = "Leave the old block and element untouched on a failed insertion into a fresh or reused slot."
clauses = ["hive.modifiers"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hive>
struct Pin {
  int n;
  static inline int count;
  explicit Pin(int v) : n(v) {
    if (v < 0)
      throw 10;
    ++count;
  }
  Pin(const Pin &) = delete;
  Pin(Pin &&) = delete;
  ~Pin() { --count; }
};
int main() {
  {
    std::hive<Pin> h(std::hive_limits(2, 2));
    auto p = h.emplace(20);
    auto q = h.emplace_hint(p, 22);
    auto end = h.end();
    try {
      h.emplace(-1);
      return 1;
    } catch (int n) {
      if (n != 10)
        return 2;
    }
    if (h.size() != 2 || h.capacity() != 2 || p->n != 20 || end != h.end() ||
        Pin::count != 2)
      return 3;
    h.erase(p);
    try {
      h.emplace(-2);
      return 4;
    } catch (int n) {
      if (n != 10)
        return 5;
    }
    if (h.size() != 1 || q != h.begin() || Pin::count != 1 || q->n != 22)
      return 6;
    auto r = h.emplace(q->n - 2);
    if (r->n + q->n != 42)
      return 7;
  }
  return Pin::count ? 8 : 42;
}
