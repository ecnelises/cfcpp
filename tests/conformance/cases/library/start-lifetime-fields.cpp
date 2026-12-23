/* cf-test
purpose = "Construct selected nested aggregate members after a union switch."
clauses = ["obj.lifetime","basic.memobj"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_start_lifetime = 202603}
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
int main() {
  U u{7};
  std::start_lifetime(u.p);
  std::construct_at(&u.p.x, 40, 2);
  return u.p.x.a + u.p.x.b;
}
