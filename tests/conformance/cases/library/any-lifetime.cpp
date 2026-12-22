/* cf-test
purpose = "Copy, move, swap, reset and scope exit release every constructed object exactly once"
clauses = ["any.cons","any.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
int count = 0;
struct X {
  int v;
  X(int n) : v(n) { ++count; }
  X(const X &x) : v(x.v) { ++count; }
  X(X &&x) noexcept : v(x.v) { ++count; }
  ~X() { --count; }
};
int main() {
  {
    std::any x(std::in_place_type<X>, 42);
    std::any y = x;
    std::any z = std::move(y);
    z.swap(x);
    y.reset();
    if (count != 2)
      return 1;
    x.reset();
    if (count != 1)
      return 2;
  }
  return count ? 3 : 42;
}
