/* cf-test
purpose = "Apply real and complex operations to individual array elements."
clauses = ["valarray.transcend", "complex.transcendentals"]
mode = "run"
result = 42
hosted = true
*/
#include <complex>
#include <valarray>
int main() {
  std::valarray<double> a{1, 4, 9, 16};
  std::valarray<double> root = std::sqrt(a);
  if (std::abs(root - std::pow(a, .5)).max() > 1e-13)
    return 1;
  std::valarray<double> t = std::atan2(a, 0.);
  if ((t > 1.).min() != true)
    return 2;
  std::valarray<std::complex<double>> z{{1., 0.}, {3., 4.}};
  std::valarray<std::complex<double>> p = std::sqrt(z);
  return p[1] == std::complex<double>(2., 1.) ? 42 : 3;
}
