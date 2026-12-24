/* cf-test
purpose = "Permit explicit floating conversions at every rank while excluding implicit rank loss involving extended types."
clauses = ["conv.double", "expr.static.cast", "meta.rel"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <stdfloat>
#include <type_traits>
using F = std::float32_t;
using D = std::float64_t;
static_assert(!std::is_convertible_v<double, F> &&
              !std::is_convertible_v<D, float>);
static_assert(!std::is_convertible_v<long double, D> &&
              !std::is_convertible_v<D, F>);
static_assert(std::is_convertible_v<D, double> &&
              std::is_convertible_v<F, double>);
static_assert(std::is_convertible_v<float, F> &&
              std::is_convertible_v<D, long double>);
static_assert(std::is_convertible_v<long double, float>);
static_assert(!std::is_constructible_v<F, D>);
struct Choice {
  operator float() const { return 42; }
  operator D() { return 0.F64; }
};
int main() {
  D d = 0.1F64;
  F x = static_cast<F>(d);
  F y = F(d);
  Choice v;
  float z = v;
  return x == 0.1f32 && y == x && static_cast<float>(d) == x ? int(z) : 1;
}
