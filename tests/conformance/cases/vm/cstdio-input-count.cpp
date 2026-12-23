/* cf-test
purpose = "Require a matching signed integer pointer for a count conversion."
clauses = ["cstdio.syn","c.files"]
mode = "vm-ub"
code = "E.vm.ub.format"
*/
#include <cstdio>
int main() {
  unsigned x;
  return std::sscanf("abc", "%n", &x); // cf-fail
}
