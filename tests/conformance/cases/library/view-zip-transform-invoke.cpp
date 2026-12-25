/* cf-test
purpose = "Invoke a pointer to data member as a projection."
clauses = ["range.zip.transform.iterator", "range.zip.transform.overview"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
#include <utility>
using namespace std;
struct Cell { int value; };
int main() {
  Cell cells[]{{20}, {22}};
  auto v = views::zip_transform(&Cell::value, cells);
  return v.front() + v.back();
}
