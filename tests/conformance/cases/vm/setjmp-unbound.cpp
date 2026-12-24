/* cf-test
purpose = "Reject a jump when no context has been saved in this object."
clauses = ["csetjmp.syn"]
mode = "vm-ub"
code = "E.vm.ub.longjmp"
*/
#include <csetjmp>
std::jmp_buf env;
int main() {
  std::longjmp(env, 1); // cf-fail
}
