/* cf-test
purpose = "Changing an object lifetime explicitly can preserve the same type and address."
clauses = ["ptr.launder", "basic.life", "obj.lifetime"]
mode = "run"
result = 42
years = [23, 26]
reference_requires = {__cpp_lib_start_lifetime_as = 202207}
*/
#include <memory>
#include <new>
struct X { int n; };
struct Y { int m; };
int main() {
  X x{42};
  auto old = &x;
  std::start_lifetime_as<X>(old);
  return old->n;
}
