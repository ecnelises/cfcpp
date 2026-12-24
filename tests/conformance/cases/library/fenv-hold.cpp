/* cf-test
purpose = "Hold exceptions, change rounding and merge pending exceptions into a saved environment."
clauses = ["cfenv.syn", "cfenv"]
mode = "run"
result = 42
hosted = true
*/
#include <fenv.h>
#include <float.h>
int main() {
  fenv_t saved, initial;
  if (fegetenv(&initial) || fesetround(FE_DOWNWARD) ||
      feraiseexcept(FE_DIVBYZERO))
    return 1;
  if (feholdexcept(&saved) || fetestexcept(FE_ALL_EXCEPT) ||
      fegetround() != FE_DOWNWARD)
    return 2;
  if (fesetround(FE_UPWARD) || FLT_ROUNDS != 2 || feraiseexcept(FE_INVALID))
    return 3;
  if (feupdateenv(&saved) || fegetround() != FE_DOWNWARD || FLT_ROUNDS != 3)
    return 4;
  if (fetestexcept(FE_ALL_EXCEPT) != (FE_DIVBYZERO | FE_INVALID))
    return 5;
  if (fesetround(-1) == 0 || fegetround() != FE_DOWNWARD)
    return 6;
  if (fesetenv(FE_DFL_ENV) || fetestexcept(FE_ALL_EXCEPT) || FLT_ROUNDS != 1)
    return 7;
  return fesetenv(&initial) ? 8 : 42;
}
