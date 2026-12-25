/* cf-test
purpose = "Explicit creation preserves object representation and returns a usable new pointer."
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
  X first{42};
  auto current = std::start_lifetime_as<Y>(&first);
  return std::launder(current)->m;
}
