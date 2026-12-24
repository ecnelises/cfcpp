/* cf-test
purpose = "Use a writable thread-local errno for mathematical errors without linking a hosted C library."
clauses = ["cerrno.syn", "errno", "cmath.syn"]
mode = "run"
result = 42
*/
#include <cerrno>
#include <cmath>
#include <errno.h>

int main() {
  int *slot = &errno;
  *slot = 0;
  if (!std::isnan(std::sqrt(-1.0)) || *slot != EDOM)
    return 1;
  errno = 0;
  if (!std::isinf(std::scalbn(1.0, 2000)) || *slot != ERANGE)
    return 2;
  return &errno == slot ? 42 : 3;
}
