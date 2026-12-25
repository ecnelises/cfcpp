/* cf-test
purpose = "A bidirectional list end retreats the leading window positions before the first decrement."
clauses = ["range.adjacent.iterator", "range.adjacent.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
#include <utility>
#include <list>
using namespace std;
int main() {
  list<int> a{1, 5, 37};
  auto z = a | views::pairwise;
  auto [x, y] = *--z.end();
  return x + y;
}
