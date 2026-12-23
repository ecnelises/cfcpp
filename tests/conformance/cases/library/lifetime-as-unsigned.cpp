/* cf-test
purpose = "Interpret existing little-endian bytes as an unsigned integer."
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
  alignas(unsigned) unsigned char data[4] = {42, 0, 0, 0};
  auto p = std::start_lifetime_as<unsigned>(data);
  return *p;
}
