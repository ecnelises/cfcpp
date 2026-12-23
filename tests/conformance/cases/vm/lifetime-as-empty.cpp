/* cf-test
purpose = "Do not revive a destroyed object for a zero-length request."
clauses = ["obj.lifetime","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
years = [23,26]
*/
#include <memory>
#include <type_traits>
int main() {
  int i = 42;
  std::destroy_at(&i);
  auto p = std::start_lifetime_as_array<int>(&i, 0);
  return *p; // cf-fail
}
