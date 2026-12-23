/* cf-test
purpose = "Carry implicitly created union elements through a constant copy."
clauses = ["basic.memobj","class.union","expr.const"]
mode = "run"
result = 42
hosted = true
years = [26]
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
  u.arr[1] = 40;
  u.arr[3] = 2;
  return u;
}();
static_assert(value.arr[1] + value.arr[3] == 42);
int main() { return value.arr[1] + value.arr[3]; }
