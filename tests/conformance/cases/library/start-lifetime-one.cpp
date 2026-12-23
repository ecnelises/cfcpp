/* cf-test
purpose = "Keep a one-element array live when destroying and replacing its only element."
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
  int i, j;
};
union U {
  X a[1];
};
constexpr U val = [] {
  U u;
  std::start_lifetime(u.a);
  std::construct_at(&u.a[0], 40, 2);
  std::destroy_at(&u.a[0]);
  std::start_lifetime(u.a);
  std::construct_at(&u.a[0], 39, 3);
  return u;
}();
int main() { return val.a[0].i + val.a[0].j; }
