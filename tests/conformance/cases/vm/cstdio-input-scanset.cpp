/* cf-test
purpose = "Reject a scanset without a terminating bracket."
clauses = ["cstdio.syn","c.files"]
mode = "vm-ub"
code = "E.vm.ub.format"
*/
#include <cstdio>
int main() {
  char b[4];
  return std::sscanf("c", "%3[abc", b); // cf-fail
}
