/* cf-test
purpose = "A reverse adaptor applied to a zip respects the length of the shortest input."
clauses = ["range.zip.view", "range.zip.iterator", "range.reverse.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
using namespace std;
constexpr int test() {
  int a[]{20,22,88}, b[]{2,4};
  auto z = views::zip(a, b);
  auto z1 = views::zip(a,b) | views::reverse;
  auto [x,y] = z1.front();
  return x + 20;
}
static_assert(test() == 42);
int main(){return test();}
