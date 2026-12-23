/* cf-test
purpose = "Return the supplied address with an explicitly qualified object type."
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
  int a = 1;
  auto p = std::start_lifetime_as<const int>(&a);
  static_assert(std::is_same_v<decltype(p), const int *>);
  return p == &a ? 42 : 0;
}
