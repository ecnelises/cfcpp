/* cf-test
purpose = "An unbounded sequence still supports indexed tuple access."
clauses = ["range.adjacent.iterator", "range.adjacent.sentinel"]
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
  auto z = views::iota(12) | views::adjacent<3>;
  auto [x, y, w] = z[1];
  return x + y + w;
}
