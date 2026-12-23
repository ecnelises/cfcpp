/* cf-test
purpose = "Accept an aggregate after both of its constituent subobjects are fully initialized."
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
constexpr U val = [] {
  U u;
  std::start_lifetime(u.p);
  std::construct_at(&u.p.x);
  std::construct_at(&u.p.y);
  u.p.y.a = 42;
  return u;
}();
int main() { return val.p.y.a; }
