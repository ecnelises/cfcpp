/* cf-test
purpose = "Move and swap each element of a tuple of references through the iterator customization points."
clauses = ["range.zip.iterator"]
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
  auto it = z.begin();
  static_assert(same_as<decltype(ranges::iter_move(it)),tuple<int&&,int&&>>);
  ranges::iter_swap(it,it+1);
  if(a[0]!=22 || b[0]!=4 || a[1]!=20 || b[1]!=2) return 1;
  return a[0]+a[1];
}
static_assert(test() == 42);
int main(){return test();}
