/* cf-test
purpose = "Check the destination type for a floating input conversion."
clauses = ["cstdio.syn","c.files"]
mode = "vm-ub"
code = "E.vm.ub.format"
*/
#include <cstdio>
int main() {
  unsigned int x;
  return std::sscanf("1.2", "%f", &x); // cf-fail
}
