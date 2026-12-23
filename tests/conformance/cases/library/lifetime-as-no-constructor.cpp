/* cf-test
purpose = "Create an implicit-lifetime class without calling its default constructor."
clauses = ["obj.lifetime","basic.life"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_start_lifetime_as = 202207}
*/
#include <memory>
#include <type_traits>
struct X {
  static int calls;
  int i;
  X() { ++calls; }
};
int X::calls;
int main() {
  alignas(X) unsigned char buf[sizeof(X)] = {42};
  auto p = std::start_lifetime_as<X>(buf);
  return X::calls ? 1 : p->i;
}
