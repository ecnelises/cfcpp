/* cf-test
purpose = "Preserve cv and value categories while decomposing and applying complex values."
clauses = ["complex.tuple", "tuple.apply"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <complex>
#include <tuple>
using C = std::complex<double>;
static_assert(std::tuple_size_v<C> == 2);
static_assert(std::is_same_v<std::tuple_element_t<1, const C>, const double>);
static_assert(std::is_same_v<decltype(std::get<1>(C())), double &&>);
constexpr int test() {
  C z(2, 5);
  auto &[x, y] = z;
  x = 36;
  std::get<1>(z)++;
  return std::apply([](double a, double b) { return int(a + b); }, z);
}
static_assert(test() == 42);
int main() { return test(); }
