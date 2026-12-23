/* cf-test
purpose = "Reject forming a reference just past the bitset."
clauses = ["bitset.members"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <bitset>
int main() {
  std::bitset<128> b;
  b[128] = true; // cf-fail
}
