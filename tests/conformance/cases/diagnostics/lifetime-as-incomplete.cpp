/* cf-test
purpose = "Require complete array elements even when the extent is zero."
clauses = ["obj.lifetime"]
mode = "diagnose"
code = "E.static_assert"
years = [23,26]
reference_requires = {__cpp_lib_start_lifetime_as = 202207}
*/
#include <memory>
#include <type_traits>
struct X;
int main() {
  void *p = nullptr;
  std::start_lifetime_as_array<X>(p, 0); // cf-fail
  return 0;
}
