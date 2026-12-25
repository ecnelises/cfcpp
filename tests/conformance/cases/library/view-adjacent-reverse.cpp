/* cf-test
purpose = "A bidirectional common end supports decrement and indexing with a negative displacement."
clauses = ["range.adjacent.view", "range.adjacent.iterator"]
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
  int a[]{5, 10, 12, 20};
  auto v = views::adjacent<3>(a);
  auto it = --v.end();
  if (it != v.begin() + 1 || it - v.begin() != 1) return 1;
  if (it[-1] != tuple(5, 10, 12)) return 2;
  auto [x, y, z] = *it;
  return x + y + z;
}
