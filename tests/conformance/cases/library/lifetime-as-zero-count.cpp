/* cf-test
purpose = "Leave all existing values untouched for an empty array request."
clauses = ["obj.lifetime","basic.life"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_start_lifetime_as = 202207}
*/
#include <memory>
#include <type_traits>
int main() {
  int a[2] = {40, 2};
  void *q = a;
  auto p = std::start_lifetime_as_array<int>(q, 0);
  return p == q ? a[0] + a[1] : 1;
}
