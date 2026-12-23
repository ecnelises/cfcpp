/* cf-test
purpose = "Reject a negative Laguerre argument and a point outside the Legendre interval."
clauses = ["sf.cmath", "sf.cmath.laguerre", "sf.cmath.legendre"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <cerrno>
int main() {
  errno = 0;
  if (!std::isnan(std::laguerre(3, -1)) || errno != EDOM)
    return 1;
  errno = 0;
  if (!std::isnan(std::legendre(0, -1.1)) || errno != EDOM)
    return 2;
  errno = 0;
  return std::isnan(std::assoc_laguerre(1, 2, NAN)) && errno == 0 ? 42 : 3;
}
