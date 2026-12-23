/* cf-test
purpose = "Operate on matrices with different storage orders without touching row padding."
clauses = ["linalg.algs.blas1.copy", "linalg.algs.blas1.add", "linalg.algs.blas1.swap", "linalg.algs.blas1.scal"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <linalg>
namespace la = std::linalg;
int main() {
  using E = std::extents<int, 2, 3>;
  int raw[9] = {1, 2, 3, 0, 4, 5, 6, 0, 0}, output[6]{};
  std::mdspan a(raw, std::layout_right_padded<4>::mapping<E>{});
  std::mdspan<int, E, std::layout_left> b(output, E{});
  la::copy(std::execution::par, a, b);
  if (output[1] != 4 || output[3] != 5 || output[5] != 6)
    return 1;
  la::scale(6, b);
  la::add(std::execution::seq, b, a, a);
  if (raw[3] != 0 || raw[7] != 0 || raw[0] != 7 || raw[5] != 35)
    return 2;
  la::swap_elements(a, b);
  return b[1, 2];
}
