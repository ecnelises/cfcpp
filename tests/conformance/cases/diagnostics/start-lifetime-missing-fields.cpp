/* cf-test
purpose = "Require the constituent values of a live explicitly started class."
clauses = ["basic.memobj","expr.const","obj.lifetime"]
mode = "diagnose"
code = "E.constexpr"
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
constexpr U val = [] { // cf-fail
  U u;
  std::start_lifetime(u.p);
  return u;
}();
int main() { return 42; }
