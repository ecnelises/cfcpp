/* cf-test
purpose = "Combine scaled and unscaled vector views and allow output aliasing in addition."
clauses = ["linalg.algs.blas1.copy", "linalg.algs.blas1.add", "linalg.algs.blas1.swap", "linalg.algs.blas1.scal"]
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
  int x[] = {1, 2, 3}, y[] = {10, 20, 30}, out[3]{};
  mdspan a(x), b(y), c(out);
  la::copy(a, c);
  la::scale(execution::par, 2, c);
  la::add(la::scaled(3, a), b, c);
  if (c[2] != 39 || c[1] != 26 || c[0] != 13)
    return 1;
  la::swap_elements(execution::seq, c, b);
  la::add(a, la::scaled(-1, a), a);
  return b[0] + b[1] + c[2] / 10 + a[2];
}
