/* cf-test
purpose = "Prefer member size and widen the signed result to at least ptrdiff_t"
clauses = ["range.prim.size","range.prim.ssize"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct X {
  short size() const noexcept { return 42; }
  bool empty() { return false; }
  friend int size(X &) { return 2; }
};
int main() {
  X x;
  static_assert(noexcept(std::ranges::size(x)));
  static_assert(std::same_as<decltype(std::ranges::ssize(x)), std::ptrdiff_t>);
  return !std::ranges::empty(x) ? std::ranges::ssize(x) : 0;
}
