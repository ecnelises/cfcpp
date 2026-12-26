/* cf-test
purpose = "Read through a random access view with a legacy input category in ordinary and policy algorithms."
clauses = ["algorithms.requirements", "lower.bound", "alg.search", "reduce"]
mode = "run"
hosted = true
years = [23, 26]
result = 42
reference_requires = {__cpp_lib_algorithm_iterator_requirements = 202207}
*/
#include <algorithm>
#include <execution>
#include <numeric>
#include <ranges>
#include <type_traits>
static_assert(__cpp_lib_algorithm_iterator_requirements >= 202207L);
int main() {
  auto view = std::views::iota(1, 7) |
              std::views::transform([](int x) { return x * 2; });
  using I = decltype(view.begin());
  static_assert(std::random_access_iterator<I>);
  static_assert(
      std::is_same_v<typename std::iterator_traits<I>::iterator_category,
                     std::input_iterator_tag>);
  auto first = view.begin(), last = view.end();
  if (*std::lower_bound(first, last, 5) != 6)
    return 1;
  if (*std::max_element(first, last) != 12)
    return 2;
  if (std::search_n(first, last, 1, 4) != first + 1)
    return 3;
  if (!std::is_sorted(first, last))
    return 4;
  int b[6]{};
  if (std::copy(std::execution::par, first, last, b) != b + 6 || b[3] != 8)
    return 5;
  return std::reduce(std::execution::seq, first, last, 0);
}
