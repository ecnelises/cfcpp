/* cf-test
purpose = "Swap non-overlapping windows and observe a write through the next overlapping window."
clauses = ["range.adjacent.iterator", "range.adjacent.overview"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
#include <utility>
using namespace std;
int main() {
  int a[]{1, 3, 5, 7};
  auto z = views::pairwise(a);
  auto it = z.begin();
  static_assert(same_as<decltype(ranges::iter_move(it)), tuple<int &&, int &&>>);
  ranges::iter_swap(it, it + 2);
  if (a[0] != 5 || a[1] != 7 || a[2] != 1 || a[3] != 3) return 0;
  get<1>(z[0]) = 37;
  return get<0>(z[1]) + a[0];
}
