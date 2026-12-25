/* cf-test
purpose = "Convert a mutable zip iterator to its const-view counterpart."
clauses = ["range.zip.iterator", "range.zip.view"]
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
  int a[]{20,22,88}, b[]{2,4};
  auto z = views::zip(a, b);
  auto z1 = views::zip(views::single(40),views::single(2));
  auto first = z1.begin();
  auto it = as_const(z1).begin();
  it = first;
  auto [x,y] = *it;
  return x+y;
}
static_assert(test() == 42);
int main(){return test();}
