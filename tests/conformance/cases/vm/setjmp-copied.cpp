/* cf-test
purpose = "A copy of the buffer is not the object used to save the continuation."
clauses = ["csetjmp.syn"]
mode = "vm-ub"
code = "E.vm.ub.longjmp"
*/
#include <csetjmp>
#include <cstring>
int main() {
  std::jmp_buf a, b;
  if (setjmp(a) == 0) {
    std::memcpy(b, a, sizeof a);
    std::longjmp(b, 1); // cf-fail
  }
  return 0;
}
