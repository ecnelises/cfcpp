/* cf-test
purpose = "A user-provided default constructor template permits const member initialization."
clauses = ["class.default.ctor", "class.base.init"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  int x;
  template<class T = int> B() noexcept : x(42) {}
  B(int v) : x(v) {}
};
struct D {
  const B b;
};
static_assert(std::is_nothrow_default_constructible_v<D>);
int main() {
  D d;
  return d.b.x;
}
