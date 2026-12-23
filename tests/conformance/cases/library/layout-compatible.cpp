/* cf-test
purpose = "Compatible members may differ in cv but must agree in type layout and required alignment."
clauses = ["meta.rel","class.mem"]
mode = "constexpr"
*/
#include <type_traits>
struct X {
  int n;
  const char a;
};
struct Y {
  const int x;
  volatile char b;
};
struct Z {
  unsigned n;
  char c;
};
struct Q {
  alignas(8) int x;
  char b;
};
static_assert(std::is_layout_compatible_v<X, Y> &&
              !std::is_layout_compatible_v<X, Z> &&
              !std::is_layout_compatible_v<X, Q>);
