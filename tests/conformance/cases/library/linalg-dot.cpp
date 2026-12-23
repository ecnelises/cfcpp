/* cf-test
purpose = "Widen the operands before computing each product for a higher precision accumulator."
clauses = ["linalg.algs.blas1.dot"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <linalg>
using namespace std;
namespace la = std::linalg;
int main() {
  float x[] = {4097, 4096}, y[] = {4097, -4098};
  if (la::dot(mdspan(x), mdspan(y), 41.) != 42.)
    return 1;
  int a[] = {1, 2, 3}, b[] = {5, 6, 7};
  static_assert(is_same_v<decltype(la::dot(mdspan(a), mdspan(b))), int>);
  auto s = la::dot(execution::par_unseq, mdspan(a), mdspan(b));
  return s == 38 ? la::dotc(mdspan(a), mdspan(b), 4) : 2;
}
