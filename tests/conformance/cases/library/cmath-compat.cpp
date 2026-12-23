/* cf-test
purpose = "Expose the C compatibility names and preserve a wider direction argument."
clauses = ["cmath.syn", "c.math"]
mode = "run"
result = 42
hosted = true
*/
#include <math.h>
#include <cmath>
int main() {
  if (nexttowardf(1.0f, 1.0000000001L) != 0x1.000002p0f)
    return 1;
  if (!isnan(nan("")) || !signbit(copysign(1.0, -0.0)))
    return 2;
  return std::sqrt(16.0) == 4 && sqrtf(9.0f) == 3 ? 42 : 3;
}
