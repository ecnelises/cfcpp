/* cf-test
purpose = "Use the single-object array rules for adjacent pointers in either order."
clauses = ["numeric.ops.midpoint","basic.compound"]
mode = "run"
result = 42
hosted = true
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
int main() {
  int x = 42;
  int *p = &x;
  return std::midpoint(p, p) == p && std::midpoint(p + 1, p) == p + 1 &&
                 std::midpoint(p, p + 1) == p
             ? *p
             : 1;
}
