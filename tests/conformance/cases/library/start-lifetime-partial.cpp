/* cf-test
purpose = "Keep the previously constructed field when repeating a lifetime start."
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
union U {
  int i;
  X x;
};
int main() {
  U u{42};
  std::start_lifetime(u.x);
  std::construct_at(&u.x.a, 40);
  std::start_lifetime(u.x);
  std::construct_at(&u.x.b, 2);
  return u.x.a + u.x.b;
}
