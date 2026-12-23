/* cf-test
purpose = "Apply single-object creation to a known-bound array type."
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
  alignas(int) unsigned char b[8] = {40, 0, 0, 0, 2, 0, 0, 0};
  auto p = std::start_lifetime_as<int[2]>(b);
  return (*p)[0] + (*p)[1];
}
