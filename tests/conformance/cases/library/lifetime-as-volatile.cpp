/* cf-test
purpose = "Preserve volatile qualification for an array."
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
  alignas(unsigned) unsigned char data[8] = {40, 0, 0, 0, 2, 0, 0, 0};
  volatile void *q = data;
  auto p = std::start_lifetime_as_array<unsigned>(q, 2);
  static_assert(std::is_same_v<decltype(p), volatile unsigned *>);
  return p[0] + p[1];
}
