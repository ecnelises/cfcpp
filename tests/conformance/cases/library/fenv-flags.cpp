/* cf-test
purpose = "Save, clear and replace individual exception flags without disturbing unrelated flags."
clauses = ["cfenv.syn", "cfenv"]
mode = "run"
result = 42
hosted = true
*/
#include <cfenv>
#if !(FE_ALL_EXCEPT & FE_INEXACT) || (FE_OVERFLOW & FE_INVALID)
#error invalid exception masks
#endif
int main() {
  if (std::fesetenv(FE_DFL_ENV) || std::fetestexcept(FE_ALL_EXCEPT))
    return 1;
  constexpr int both = FE_INEXACT | FE_OVERFLOW;
  std::fexcept_t saved;
  if (std::feraiseexcept(both) || std::fegetexceptflag(&saved, both))
    return 2;
  if (std::feclearexcept(FE_INEXACT) ||
      std::fetestexcept(FE_ALL_EXCEPT) != FE_OVERFLOW)
    return 3;
  if (std::feraiseexcept(FE_DIVBYZERO) ||
      std::fesetexceptflag(&saved, FE_INEXACT))
    return 4;
  if (std::fetestexcept(FE_ALL_EXCEPT) != (both | FE_DIVBYZERO))
    return 5;
  std::feclearexcept(FE_ALL_EXCEPT);
  if (std::fegetexceptflag(&saved, FE_ALL_EXCEPT) ||
      std::feraiseexcept(FE_ALL_EXCEPT))
    return 6;
  if (std::fesetexceptflag(&saved, both) ||
      std::fetestexcept(FE_ALL_EXCEPT) != (FE_ALL_EXCEPT & ~both))
    return 7;
  return 42;
}
