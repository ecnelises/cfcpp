/* cf-test
purpose = "Use the target long range and preserve the stop pointer on signed saturation."
clauses = ["cstdlib.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
int main() {
  char *p;
  errno = 0;
  auto n = strtol("-2147483649?", &p, 10);
  if (*p != '?')
    return 1;
  if (sizeof(long) == 4) {
    if (n != LONG_MIN || errno != ERANGE)
      return 2;
  } else if (n != -2147483649LL || errno)
    return 3;
  return atoi(" +021p") + atol("  -1") + atoll("22");
}
