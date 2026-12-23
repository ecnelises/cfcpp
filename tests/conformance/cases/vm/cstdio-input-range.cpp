/* cf-test
purpose = "Diagnose a decimal value outside the signed char range."
clauses = ["cstdio.syn","c.files"]
mode = "vm-ub"
code = "E.vm.ub.format-range"
*/
#include <cstdio>
int main() {
  signed char x;
  return std::sscanf("128", "%hhd", &x); // cf-fail
}
