/* cf-test
purpose = "Determine new noexcept from allocation and initialization."
clauses = ["expr.new","expr.unary.noexcept"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
struct X {
  void *operator new(std::size_t n) noexcept { return nullptr; }
};
int main() {
  static_assert(noexcept(new X));
  static_assert(noexcept(new (std::nothrow) int));
  static_assert(!noexcept(new int));
  int i = 0;
  static_assert(noexcept(new (&i) int(42)));
  return 42;
}
