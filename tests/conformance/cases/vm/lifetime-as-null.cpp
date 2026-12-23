/* cf-test
purpose = "Reject null storage for a nonempty object."
clauses = ["obj.lifetime","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.null"
years = [23,26]
*/
#include <memory>
#include <type_traits>
int main() {
  void *p = nullptr;
  auto q = std::start_lifetime_as<int>(p); // cf-fail
  return 0;
}
