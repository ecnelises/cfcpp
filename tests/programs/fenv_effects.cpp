// Observe status changes made by arithmetic, including discarded results.
#include <cfenv>
#include <cmath>
#include <limits>

#pragma STDC FENV_ACCESS ON

int main() {
  if (std::fesetenv(FE_DFL_ENV))
    return 1;
  using L = std::numeric_limits<double>;
  double high = L::max(), small = L::min();
  std::feclearexcept(FE_ALL_EXCEPT);
  (void)(high * 2.0);
  if (std::fetestexcept(FE_ALL_EXCEPT) != (FE_OVERFLOW | FE_INEXACT))
    return 2;
  std::feclearexcept(FE_OVERFLOW);
  if (std::fetestexcept(FE_ALL_EXCEPT) != FE_INEXACT)
    return 3;
  std::feclearexcept(FE_ALL_EXCEPT);
  (void)(small * small);
  if (std::fetestexcept(FE_ALL_EXCEPT) != (FE_UNDERFLOW | FE_INEXACT))
    return 4;
  std::feclearexcept(FE_ALL_EXCEPT);
  (void)(small * 0.5);
  if (std::fetestexcept(FE_ALL_EXCEPT))
    return 5;
  double inf = L::infinity();
  (void)(inf - inf);
  if (!std::fetestexcept(FE_INVALID))
    return 6;
  std::feclearexcept(FE_ALL_EXCEPT);
  (void)(10.0 / 3.0);
  if (!std::fetestexcept(FE_INEXACT))
    return 7;
  std::feclearexcept(FE_ALL_EXCEPT);
  (void)(10.0 / 3.0);
  if (!std::fetestexcept(FE_INEXACT))
    return 8;
  std::feclearexcept(FE_ALL_EXCEPT);
  (void)static_cast<float>(0x1.000001p0);
  if (!std::fetestexcept(FE_INEXACT))
    return 9;
  std::feclearexcept(FE_ALL_EXCEPT);
  (void)std::sqrt(2.0);
  if (!std::fetestexcept(FE_INEXACT))
    return 10;
  std::fesetround(FE_DOWNWARD);
  double down = std::sqrt(2.0);
  std::fesetround(FE_UPWARD);
  double up = std::sqrt(2.0);
  if (std::nextafter(down, up) != up || down >= up)
    return 11;
  return 42;
}
