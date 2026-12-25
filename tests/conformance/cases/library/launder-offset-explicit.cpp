/* cf-test
purpose = "An explicit lifetime start in a slot retains the representation and other slots."
clauses = ["basic.life", "obj.lifetime", "ptr.launder"]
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
  alignas(X) unsigned char pool[3*sizeof(X)];
  auto first = new (pool) X{6};
  auto second = new (pool + sizeof(X)) X{36};
  auto p = std::start_lifetime_as<Y>(second);
  return first->n + std::launder(p)->m;
}
