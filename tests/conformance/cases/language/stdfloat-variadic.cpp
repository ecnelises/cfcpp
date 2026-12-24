/* cf-test
purpose = "Keep extended floating-point types unchanged by the default argument promotions."
clauses = ["expr.call", "conv.fpprom", "cstdarg.syn"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <cstdarg>
#include <stdfloat>
using F = std::float32_t;
using D = std::float64_t;
int sum(int i, ...) {
  std::va_list a;
  va_start(a, i);
  F x = va_arg(a, F);
  double y = va_arg(a, double);
  D z = va_arg(a, D);
  F w = va_arg(a, F);
  va_end(a);
  return int(i + x + y + z + w);
}
int main() { return sum(2, 8.5f32, 2.5f, 21.25f64, 7.75F32); }
