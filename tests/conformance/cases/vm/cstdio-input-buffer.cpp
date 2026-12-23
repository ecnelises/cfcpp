/* cf-test
purpose = "Require room for the null terminator on string input."
clauses = ["cstdio.syn","c.files"]
mode = "vm-ub"
code = "E.vm.ub.bounds"
*/
#include <cstdio>
int main() {
  char b[3];
  return std::sscanf("abc", "%3s", b); // cf-fail
}
