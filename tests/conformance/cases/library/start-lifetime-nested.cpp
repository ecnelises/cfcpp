/* cf-test
purpose = "Track independent scalar elements in a multidimensional union member."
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
  int arr[2][3];
};
constexpr U value = [] {
  U u;
  std::start_lifetime(u.arr);
  u.arr[1][1] = 40;
  u.arr[0][2] = 2;
  return u;
}();
int main() { return value.arr[1][1] + value.arr[0][2]; }
