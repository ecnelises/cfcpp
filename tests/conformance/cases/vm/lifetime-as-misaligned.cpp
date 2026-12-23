/* cf-test
purpose = "Require alignment for the new object type."
clauses = ["obj.lifetime","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.alignment"
years = [23,26]
*/
#include <memory>
#include <type_traits>
int main() {
  alignas(int) unsigned char data[8] = {};
  auto p = std::start_lifetime_as<int>(data + 1); // cf-fail
  return 0;
}
