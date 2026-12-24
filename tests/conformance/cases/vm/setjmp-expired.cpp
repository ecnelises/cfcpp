/* cf-test
purpose = "A buffer saved by a function that has returned cannot be resumed."
clauses = ["csetjmp.syn"]
mode = "vm-ub"
code = "E.vm.ub.longjmp"
*/
#include <csetjmp>
std::jmp_buf env;
void save() { setjmp(env); }
int main() {
  save();
  std::longjmp(env, 1); // cf-fail
}
