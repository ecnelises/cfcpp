/* cf-test
purpose = "Recover the values of two successive objects from copied bytes."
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
  alignas(int) unsigned char bytes[16];
  int a[] = {40, 2};
  std::memcpy(bytes, a, sizeof(a));
  auto p = std::start_lifetime_as_array<int>(bytes, 2);
  return p[0] + p[1];
}
