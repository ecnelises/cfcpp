/* cf-test
purpose = "An empty input makes a nonempty pack of views produce no tuples."
clauses = ["range.zip.view", "range.zip.overview"]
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
  auto c=views::zip(a,views::empty<int>);
  return c.empty() && c.begin()==c.end() ? 42 : 0;
}
static_assert(test() == 42);
int main(){return test();}
