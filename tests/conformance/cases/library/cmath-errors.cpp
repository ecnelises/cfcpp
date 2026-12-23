/* cf-test
purpose = "Observe domain and range errors through the selected math error interface."
clauses = ["cmath.syn", "cerrno.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cerrno>
#include <cmath>
int main() {
  errno = 0;
  double x = std::sqrt(-1.0);
  if (!std::isnan(x) || ((math_errhandling & MATH_ERRNO) && errno != EDOM))
    return 1;
  errno = 0;
  double y = std::ldexp(1.0, 1024);
  if (!std::isinf(y) || ((math_errhandling & MATH_ERRNO) && errno != ERANGE))
    return 2;
  return 42;
}
