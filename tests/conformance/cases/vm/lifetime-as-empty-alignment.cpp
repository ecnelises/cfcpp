/* cf-test
purpose = "Keep the nonnull alignment requirement for zero extent."
clauses = ["obj.lifetime","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.alignment"
years = [23,26]
*/
#include <memory>
#include <type_traits>
int main() {
  alignas(int) unsigned char data[8] = {};
  auto p = std::start_lifetime_as_array<int>(data + 1, 0); // cf-fail
  return 0;
}
