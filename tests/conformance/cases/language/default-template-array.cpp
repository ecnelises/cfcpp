/* cf-test
purpose = "Propagate default constructor deduction and noexcept through nested member arrays."
clauses = ["class.default.ctor", "except.spec"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  int n;
  template<class T = int> B() noexcept : n(14) {}
  B(int v) : n(v) {}
};
struct C {
  B items[3];
};
struct D {
  C c;
};
static_assert(std::is_nothrow_default_constructible_v<D>);
int main() {
  D d;
  return d.c.items[0].n + d.c.items[1].n + d.c.items[2].n;
}
