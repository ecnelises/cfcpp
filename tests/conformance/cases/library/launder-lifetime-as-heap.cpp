/* cf-test
purpose = "Explicit creation updates the identity of a dynamically allocated object."
clauses = ["ptr.launder", "basic.life", "obj.lifetime"]
mode = "run"
result = 42
years = [23, 26]
reference_requires = {__cpp_lib_start_lifetime_as = 202207}
hosted = true
*/
#include <memory>
#include <new>
struct X { int n; };
struct Y { int m; };
int main() {
  void* bytes = ::operator new(sizeof(X));
  auto first = new (bytes) X{42};
  auto current = std::start_lifetime_as<Y>(first);
  int n = std::launder(current)->m;
  ::operator delete(bytes);
  return n;
}
