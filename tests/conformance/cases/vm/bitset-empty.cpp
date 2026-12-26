/* cf-test
purpose = "Indexing an empty bitset has no valid bit."
clauses = ["bitset.members"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <bitset>
int main() {
  std::bitset<0> b;
  return b[0]; // cf-fail
}
