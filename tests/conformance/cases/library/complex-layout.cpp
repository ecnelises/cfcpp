/* cf-test
purpose = "Read and write complex components through array and pointer views."
clauses = ["complex.numbers", "expr.reinterpret.cast"]
mode = "run"
result = 42
hosted = true
*/
#include <complex>
#include <type_traits>
using C = std::complex<double>;
static_assert(std::is_standard_layout_v<C>);
static_assert(sizeof(C) == 2 * sizeof(double));
static_assert(alignof(C) == alignof(double));
static_assert(std::is_convertible_v<std::complex<float>, C>);
static_assert(!std::is_convertible_v<C, std::complex<float>>);
static_assert(!std::is_convertible_v<std::complex<long double>, C>);
int main() {
  C sample[3]{{1., 2.}, {3., 4.}, {5., 6.}};
  double *p = reinterpret_cast<double *>(sample);
  if (p[0] != 1 || p[5] != 6)
    return 1;
  double(&r)[2] = reinterpret_cast<double(&)[2]>(sample[1]);
  if (r[0] != 3 || r[1] != 4)
    return 2;
  p[2] = 38;
  return sample[1].real() + r[1];
}
