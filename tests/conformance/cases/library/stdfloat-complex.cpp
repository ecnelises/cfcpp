/* cf-test
purpose = "Instantiate complex arithmetic and uniform distributions with extended component types."
clauses = ["stdfloat.syn", "complex.ops", "rand.dist.uni.real"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <complex>
#include <random>
#include <stdfloat>
template <class T> bool test() {
  std::complex<T> x(T(3), T(4));
  auto y = x * x;
  if (y.real() != T(-7) || y.imag() != T(24) || std::abs(x) != T(5))
    return false;
  std::minstd_rand gen(123);
  std::uniform_real_distribution<T> sample(T(2), T(4));
  T result = sample(gen);
  return result >= 2 && result < 4;
}
int main() { return test<std::float32_t>() && test<std::float64_t>() ? 42 : 1; }
