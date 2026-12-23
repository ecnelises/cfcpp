/* cf-test
purpose = "Allow copying an active array with no live elements."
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
  return u;
}();
int main() {
  auto u = value;
  u.arr[1] = 42;
  return u.arr[1];
}
