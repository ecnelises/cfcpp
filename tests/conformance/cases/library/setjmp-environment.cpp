/* cf-test
purpose = "A nonlocal jump leaves floating-point state as it was when longjmp was called."
clauses = ["csetjmp.syn", "cfenv.syn"]
mode = "run"
result = 42
*/
#include <cfenv>
#include <csetjmp>
void go(std::jmp_buf env) {
  std::fesetround(FE_DOWNWARD);
  std::feraiseexcept(FE_INEXACT);
  std::longjmp(env, 1);
}
int main() {
  std::jmp_buf e;
  std::fesetenv(FE_DFL_ENV);
  if (setjmp(e) == 0)
    go(e);
  return std::fegetround() == FE_DOWNWARD && std::fetestexcept(FE_INEXACT) ? 42
                                                                           : 1;
}
