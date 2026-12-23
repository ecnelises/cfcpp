/* cf-test
purpose = "Construct selected class elements after starting a union array."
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
struct A {
  int a;
};
union U {
  int x;
  A arr[4];
};
constexpr U value = [] {
  U u;
  std::start_lifetime(u.arr);
  std::construct_at(&u.arr[1], 40);
  std::construct_at(&u.arr[2], 2);
  return u;
}();
static_assert(value.arr[1].a + value.arr[2].a == 42);
int main() { return value.arr[1].a + value.arr[2].a; }
