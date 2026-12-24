/* cf-test
purpose = "Saving a second continuation in one buffer replaces the earlier continuation."
clauses = ["csetjmp.syn"]
mode = "run"
result = 42
*/
#include <csetjmp>
int main() {
  std::jmp_buf e;
  if (setjmp(e))
    return 1;
  if (setjmp(e))
    return 42;
  std::longjmp(e, 1);
}
