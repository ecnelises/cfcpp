/* cf-test
purpose = "An enumeration contributes its namespace to swap lookup"
clauses = ["concept.swappable","basic.lookup.argdep"]
mode = "run"
result = 42
hosted = true
*/
#include <concepts>
namespace ns {
enum E { a = 7, b = 42 };
void swap(E &x, E &y) {
  E tmp = x;
  x = y;
  y = tmp;
}
} // namespace ns
int main() {
  auto x = ns::a, y = ns::b;
  static_assert(!noexcept(std::ranges::swap(x, y)));
  std::ranges::swap(x, y);
  return x;
}
