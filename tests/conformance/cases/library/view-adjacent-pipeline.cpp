/* cf-test
purpose = "Compose adjacent and reverse as range adaptor closures."
clauses = ["range.adjacent.overview", "range.reverse.view"]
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
  int a[]{5, 10, 17};
  auto z = views::adjacent<2>(a) | views::reverse;
  int result = 0;
  for (auto [x, y] : z)
    result += x + y;
  return result;
}
