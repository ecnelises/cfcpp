/* cf-test
purpose = "Keep pointer identity across representation copying and explicit object creation."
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
  int x = 42;
  int *p = &x;
  alignas(int *) unsigned char buf[sizeof(p)];
  std::memcpy(buf, &p, sizeof(p));
  auto pp = std::start_lifetime_as<int *>(buf);
  return **pp;
}
