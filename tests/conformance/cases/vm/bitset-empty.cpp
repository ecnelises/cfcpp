/* cf-test
purpose = "Indexing an empty bitset has no valid bit."
clauses = ["bitset.members"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <bitset>
int main() {
  std::bitset<0> b;
  return b[0]; // cf-fail
}
