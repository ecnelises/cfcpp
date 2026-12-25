/* cf-test
purpose = "C++26 tuple access on a complex number yields its real and imaginary components."
clauses = ["range.elements.overview", "range.elements.view", "range.elements.iterator", "complex.tuple"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_tuple_like = 202311 }
*/
#include <ranges>
#include <complex>
int main() {
  std::complex<double> a[]{{19, 22}};
  auto re = a | std::views::keys;
  auto im = a | std::views::values;
  re[0] += 1;
  return static_cast<int>(a[0].real() + im.front());
}
