/* cf-test
purpose = "Reject multiplication overflow before computing the storage extent."
clauses = ["obj.lifetime","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [23,26]
*/
#include <memory>
#include <type_traits>
int main() {
  int n = 4;
  auto p = std::start_lifetime_as_array<int>(&n, std::size_t(-1)); // cf-fail
  return 0;
}
