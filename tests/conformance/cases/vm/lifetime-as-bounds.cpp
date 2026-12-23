/* cf-test
purpose = "Bound the returned pointer to the created array."
clauses = ["obj.lifetime","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.bounds"
years = [23,26]
*/
#include <memory>
#include <type_traits>
int main() {
  alignas(int) unsigned char data[8] = {};
  auto p = std::start_lifetime_as_array<int>(data, 1);
  return p[1]; // cf-fail
}
