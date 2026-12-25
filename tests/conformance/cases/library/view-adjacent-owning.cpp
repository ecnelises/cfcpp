/* cf-test
purpose = "A temporary vector is held by the adjacent view and its iterators convert to const iterators."
clauses = ["range.adjacent.iterator", "ranges.syn"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
#include <utility>
#include <vector>
using namespace std;
int main() {
  auto z = views::adjacent<2>(vector<int>{20, 22});
  static_assert(!ranges::borrowed_range<decltype(z)>);
  decltype(as_const(z).begin()) first = z.begin();
  auto [x, y] = *first;
  return x + y;
}
