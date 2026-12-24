/* cf-test
purpose = "Use rank without subrank for converting complex constructors and convert component results back to the destination."
clauses = ["stdfloat.syn", "complex.members", "complex.member.ops"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <complex>
#include <stdfloat>
#include <type_traits>
using F = std::complex<std::float32_t>;
using D = std::complex<std::float64_t>;
using A = std::complex<float>;
using B = std::complex<double>;
static_assert(std::is_convertible_v<F, A> && std::is_convertible_v<A, F>);
static_assert(std::is_convertible_v<D, B> && std::is_convertible_v<B, D>);
static_assert(std::is_convertible_v<F, D> && !std::is_convertible_v<D, F>);
int main() {
  F a(3, 4);
  D b(1, 2);
  a += b;
  a -= b;
  if (a != F(3, 4))
    return 1;
  a *= b;
  if (a != F(-5, 10))
    return 2;
  a /= b;
  if (a != F(3, 4))
    return 3;
  a = b;
  A z = a;
  return z == A(1, 2) ? 42 : 4;
}
