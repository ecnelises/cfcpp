/* cf-test
purpose = "Reject precision on a character count conversion."
clauses = ["cstdio.syn","c.files"]
mode = "vm-ub"
code = "E.vm.ub.format"
*/
#include <cstdio>
int main() {
  int x;
  return std::printf("%.3n", &x); // cf-fail
}
