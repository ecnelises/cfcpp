/* cf-test
purpose = "Retain the object representation after an explicit destructor call."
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
  int i = 42;
  std::destroy_at(&i);
  auto p = std::start_lifetime_as<int>(&i);
  return *p;
}
