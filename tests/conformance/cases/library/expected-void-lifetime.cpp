/* cf-test
purpose = "Only a failing void result owns an active error, including after a move and a mixed swap."
clauses = ["expected.void.swap","expected.void.assign","expected.void.dtor"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
int count = 0;
struct E {
  int n;
  E(int v) noexcept : n(v) { ++count; }
  E(const E &other) noexcept : n(other.n) { ++count; }
  E(E &&other) noexcept : n(other.n) {
    ++count;
    other.n = 0;
  }
  E &operator=(const E &other) {
    n = other.n;
    return *this;
  }
  E &operator=(E &&other) noexcept {
    n = other.n;
    other.n = 0;
    return *this;
  }
  ~E() { --count; }
};
int main() {
  {
    std::expected<void, E> a, b(std::unexpect, 42);
    a = b;
    if (count != 2 || a.error().n != 42)
      return 1;
    b.emplace();
    b.swap(a);
    if (count != 1 || !a || b.error().n != 42)
      return 2;
    auto c = std::move(b);
    if (count != 2 || b.error().n != 0 || c.error().n != 42)
      return 3;
  }
  return count + 42;
}
