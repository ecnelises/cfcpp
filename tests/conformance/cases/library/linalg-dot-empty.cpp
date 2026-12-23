/* cf-test
purpose = "Preserve the initial value for an empty dot product and widen complex inputs."
clauses = ["linalg.algs.blas1.dot"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <complex>
#include <linalg>
namespace la = std::linalg;
int main() {
  using F = std::complex<float>;
  using D = std::complex<double>;
  F u[] = {{4097.f, 0}, {4096.f, 0}}, v[] = {{4097.f, 0}, {-4098.f, 0}};
  if (la::dotc(std::mdspan(u), std::mdspan(v), D(41, 0)) != D(42, 0))
    return 1;
  std::mdspan<F, std::dims<1>> a(u, 0);
  return la::dot(a, a, D(42, 0)) == D(42, 0) ? 42 : 2;
}
