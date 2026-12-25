/* cf-test
purpose = "Partial application of pairwise_transform accepts a piped-in range."
clauses = ["range.adjacent.transform.overview", "range.adjacent.transform.view"]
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
  auto z = a | views::pairwise_transform([](int x, int y) { return x + y; });
  return z.front() + z.back();
}
