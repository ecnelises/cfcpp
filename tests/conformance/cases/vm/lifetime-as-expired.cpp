/* cf-test
purpose = "Retaining representation bytes must not permit access through a dead object."
clauses = ["obj.lifetime","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
years = [23,26]
*/
#include <memory>
#include <type_traits>
int main() {
  int a = 42;
  std::destroy_at(&a);
  return a; // cf-fail
}
