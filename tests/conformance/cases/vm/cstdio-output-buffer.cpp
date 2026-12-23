/* cf-test
purpose = "Check the size of an unbounded formatted output destination."
clauses = ["cstdio.syn","c.files"]
mode = "vm-ub"
code = "E.vm.ub.bounds"
*/
#include <cstdio>
int main() {
  char b[3];
  return std::sprintf(b, "%d", 100); // cf-fail
}
