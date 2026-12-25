/* cf-test
purpose = "Stop a zip with an unbounded input at the first finite end."
clauses = ["range.zip.sentinel", "range.zip.view", "range.zip.overview"]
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
  auto z1 = views::zip(a,b,views::iota(1));
  int count=0;
  for(auto [x,y,n] : z1) count+=x+y-n*2;
  return count;
}
static_assert(test() == 42);
int main(){return test();}
