/* cf-test
purpose = "Keep each extended type distinct from the standard types, including in overloads and RTTI."
clauses = ["basic.extended.fp", "stdfloat.syn", "expr.typeid", "meta.rel"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <stdfloat>
#include <type_traits>
#include <typeinfo>
using F = std::float32_t;
using D = std::float64_t;
static_assert(sizeof(F) == 4 && sizeof(D) == 8);
static_assert(std::is_floating_point_v<const F> &&
              std::is_floating_point_v<volatile D>);
static_assert(std::is_arithmetic_v<F> && std::is_signed_v<D>);
static_assert(!std::is_same_v<F, float> && !std::is_same_v<D, double>);
static_assert(!std::is_same_v<D, long double> && !std::is_same_v<F, D>);
int f(float) { return 1; }
int f(double) { return 2; }
int f(long double) { return 4; }
int f(F) { return 8; }
int f(D) { return 16; }
int main() {
  if (typeid(F) == typeid(float) || typeid(D) == typeid(double) ||
      typeid(0.0f32) != typeid(F))
    return 1;
  return f(0.f) + f(0.) + f(0.L) + f(0.F32) + f(0.F64) + 11;
}
