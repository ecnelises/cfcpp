/* cf-test
purpose = "Saving a dynamic execution environment cannot form a constant expression."
clauses = ["csetjmp.syn", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [23, 26]
*/
#include <csetjmp>
constexpr int f(bool b) {
  if (b) {
    std::jmp_buf env{};
    if (setjmp(env)) // cf-fail
      return 1;
  }
  return 0;
}
static_assert(f(true) == 0); // cf-call
