/* cf-test
purpose = "Convert references into the common arithmetic type when no common reference exists."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
int main() {
  long a[]{20};
  int b[]{22};
  auto v =
      std::views::concat(std::views::empty<int>, a, std::views::empty<long>, b);
  static_assert(std::same_as<decltype(*v.begin()), long>);
  static_assert(std::ranges::random_access_range<decltype(v)>);
  auto i = v.end();
  auto j = --i;
  long n = std::ranges::iter_move(j);
  return n + *--i;
}
