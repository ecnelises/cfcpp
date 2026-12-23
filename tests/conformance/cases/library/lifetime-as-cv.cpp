/* cf-test
purpose = "Preserve combined cv qualification for a single object."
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
  alignas(unsigned) unsigned char data[4] = {42};
  const volatile void *q = data;
  auto p = std::start_lifetime_as<unsigned>(q);
  static_assert(std::is_same_v<decltype(p), const volatile unsigned *>);
  return *p;
}
