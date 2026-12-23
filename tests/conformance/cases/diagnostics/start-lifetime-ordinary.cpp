/* cf-test
purpose = "Require both fields of each live non-array class member in a constant value."
clauses = ["basic.memobj","expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
#include <memory>
#include <new>
#include <type_traits>
struct X {
  int a, b;
};
struct Pair {
  X x, y;
};
union U {
  int i;
  Pair p;
};
constexpr U value = [] { // cf-fail
  U u;
  u.p.x.a = 40;
  u.p.y.b = 2;
  return u;
}();
