/* cf-test
purpose = "Distinguish a live element with inactive fields from an inactive element."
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
  int i, j;
};
union U {
  X a[3];
};
constexpr U val = [] { // cf-fail
  U u;
  std::start_lifetime(u.a);
  std::start_lifetime(u.a[1]);
  return u;
}();
int main() { return 42; }
