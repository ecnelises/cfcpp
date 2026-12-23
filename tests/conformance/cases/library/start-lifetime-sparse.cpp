/* cf-test
purpose = "Preserve just the two live elements of a union array in a constant image."
clauses = ["basic.memobj","obj.lifetime","expr.const","expr.new"]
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
  new (&u.arr[1]) int(40);
  u.arr[2] = 2;
  return u;
}();
static_assert(value.arr[1] + value.arr[2] == 42);
int main() { return value.arr[1] + value.arr[2]; }
