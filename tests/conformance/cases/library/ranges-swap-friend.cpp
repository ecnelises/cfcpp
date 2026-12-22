/* cf-test
purpose = "A hidden friend can exchange nonmovable objects and its return value is discarded"
clauses = ["concept.swappable","basic.lookup.argdep"]
mode = "run"
result = 42
hosted = true
*/
#include <concepts>
struct X {
  int n;
  X(int i) : n(i) {}
  X(const X &) = delete;
  X &operator=(const X &) = delete;
  friend int swap(X &a, X &b) noexcept {
    int t = a.n;
    a.n = b.n;
    b.n = t;
    return 7;
  }
};
static_assert(std::swappable<X> && !std::movable<X>);
int main() {
  X a(1), b(42);
  static_assert(noexcept(std::ranges::swap(a, b)));
  static_assert(std::same_as<decltype(std::ranges::swap(a, b)), void>);
  std::ranges::swap(a, b);
  return a.n;
}
