/* cf-test
purpose = "Reading a modified nonvolatile automatic variable after longjmp uses an indeterminate value."
clauses = ["csetjmp.syn"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
years = [20, 23]
*/
#include <csetjmp>
int main() {
  std::jmp_buf env;
  int local = 8;
  if (!setjmp(env)) {
    local = 42;
    std::longjmp(env, 1);
  }
  return local; // cf-fail
}
