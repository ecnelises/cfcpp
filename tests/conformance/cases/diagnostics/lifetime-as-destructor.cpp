/* cf-test
purpose = "Require an implicit-lifetime class for single-object creation."
clauses = ["obj.lifetime"]
mode = "diagnose"
code = "E.static_assert"
years = [23,26]
reference_requires = {__cpp_lib_start_lifetime_as = 202207}
*/
#include <memory>
#include <type_traits>
struct X {
  int n;
  ~X() {}
};
int main() {
  alignas(X) unsigned char data[sizeof(X)];
  auto p = std::start_lifetime_as<X>(data); // cf-fail
  return 0;
}
