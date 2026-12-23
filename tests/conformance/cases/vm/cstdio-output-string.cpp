/* cf-test
purpose = "Reject a pointer to an integer for a string conversion."
clauses = ["cstdio.syn","c.files"]
mode = "vm-ub"
code = "E.vm.ub.format"
*/
#include <cstdio>
int main() {
  int x = 42;
  return std::printf("%s", &x); // cf-fail
}
