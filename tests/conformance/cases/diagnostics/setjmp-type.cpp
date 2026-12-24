/* cf-test
purpose = "Require the buffer argument to designate a jmp_buf."
clauses = ["csetjmp.syn"]
mode = "diagnose"
code = "E.jump.buffer"
*/
#include <csetjmp>
int main() {
  int array[16]{};
  if (setjmp(array)) // cf-fail
    return 0;
  return 1;
}
