/* cf-test
purpose = "Exclude a destroyed array element from the resulting constant value."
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
constexpr U value = [] {
  U u;
  std::start_lifetime(u.arr);
  std::construct_at(&u.arr[1], 3);
  std::construct_at(&u.arr[2], 42);
  std::destroy_at(&u.arr[1]);
  return u;
}();
int main() { return value.arr[2]; }
