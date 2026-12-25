/* cf-test
purpose = "A pairwise view produces overlapping tuples of references and borrows its input."
clauses = ["range.adjacent.overview", "range.adjacent.view", "range.adjacent.iterator", "ranges.syn"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
#include <utility>
using namespace std;
constexpr int test() {
  int a[]{5, 10, 17};
  auto v = a | views::pairwise;
  static_assert(ranges::random_access_range<decltype(v)>);
  static_assert(ranges::borrowed_range<decltype(v)>);
  static_assert(same_as<ranges::range_value_t<decltype(v)>, tuple<int, int>>);
  static_assert(same_as<ranges::range_reference_t<decltype(v)>, tuple<int &, int &>>);
  int sum = 0;
  for (auto [x, y] : v)
    sum += x + y;
  return sum;
}
static_assert(test() == 42);
int main() { return test(); }
