/* cf-test
purpose = "Do not index the unused bits of the last storage word."
clauses = ["bitset.members"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <bitset>
int main() {
  const std::bitset<65> b(42);
  return b[65]; // cf-fail
}
