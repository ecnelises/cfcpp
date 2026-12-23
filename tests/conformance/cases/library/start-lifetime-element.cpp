/* cf-test
purpose = "Explicitly start an array element and construct its fields separately."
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
  X a[3];
};
constexpr U val = [] {
  U u;
  std::start_lifetime(u.a);
  std::start_lifetime(u.a[1]);
  std::construct_at(&u.a[1].i, 40);
  std::construct_at(&u.a[1].j, 2);
  return u;
}();
int main() { return val.a[1].i + val.a[1].j; }
