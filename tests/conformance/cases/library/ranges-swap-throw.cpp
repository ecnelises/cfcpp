/* cf-test
purpose = "A potentially throwing ADL overload determines the exception specification"
clauses = ["concept.swappable","basic.lookup.argdep"]
mode = "run"
result = 42
hosted = true
*/
#include <concepts>
namespace n {
struct X {
  int n;
};
void swap(X &a, X &b) {
  int v = a.n;
  a.n = b.n;
  b.n = v;
}
} // namespace n
int main() {
  n::X x{0}, y{42};
  static_assert(!noexcept(std::ranges::swap(x, y)));
  std::ranges::swap(x, y);
  return x.n;
}
