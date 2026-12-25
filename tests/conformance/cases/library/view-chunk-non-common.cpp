/* cf-test
purpose = "Non-common chunk iteration supports a sized default sentinel without evaluating an extra element."
clauses = ["range.chunk.overview", "range.chunk.view.fwd", "range.chunk.fwd.iter"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_chunk = 202202 }
*/
#include <ranges>
int main() {
  int a[]{20, 1, 22};
  using It = std::counted_iterator<int *>;
  auto src = std::ranges::subrange(It(a, 3), std::default_sentinel);
  const auto v = src | std::views::chunk(2);
  auto i = v.begin();
  if (v.end() - i != 2 || i - v.end() != -2) return 1;
  int n = *(*i).begin();
  ++i;
  if (v.end() - i != 1) return 2;
  return n + *(*i).begin();
}
