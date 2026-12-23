/* cf-test
purpose = "Reject a noncanonical bool representation during lifetime creation."
clauses = ["obj.lifetime","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.representation"
years = [23,26]
*/
#include <memory>
#include <type_traits>
int main() {
  unsigned char data[] = {2};
  auto p = std::start_lifetime_as<bool>(data); // cf-fail
  return *p;
}
