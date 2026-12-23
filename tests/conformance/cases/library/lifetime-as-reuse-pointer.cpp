/* cf-test
purpose = "Keep a destroyed pointer's stored representation available for object creation."
clauses = ["obj.lifetime","basic.life"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_start_lifetime_as = 202207}
*/
#include <memory>
#include <type_traits>
#include <cstring>
int main() {
  int i = 42;
  int *p = &i;
  std::destroy_at(&p);
  int **pp = std::start_lifetime_as<int *>(&p);
  return **pp;
}
