/* cf-test
purpose = "Start the array member twice without discarding an already live element."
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
union U {
  int x;
  int arr[4];
};
constexpr int f() {
  U u{1};
  std::start_lifetime(u.arr);
  std::start_lifetime(u.arr);
  u.arr[0] = 40;
  std::start_lifetime(u.arr);
  u.arr[2] = 2;
  return u.arr[0] + u.arr[2];
}
static_assert(f() == 42);
int main() { return f(); }
