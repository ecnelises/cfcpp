/* cf-test
purpose = "Reject restoration after the saved environment has been overwritten."
clauses = ["csetjmp.syn"]
mode = "vm-ub"
code = "E.vm.ub.longjmp"
*/
#include <csetjmp>
#include <cstring>
int main() {
  std::jmp_buf a;
  if (setjmp(a) == 0) {
    std::memset(a, 0, sizeof a);
    std::longjmp(a, 1); // cf-fail
  }
  return 0;
}
