/* cf-test
purpose = "Zip iterator arithmetic keeps the shortest length and the sign of the difference."
clauses = ["range.zip.iterator", "range.zip.view"]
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
  auto it=z.begin(), last=z.end();
  if(last-it != 2 || it-last != -2 || !(it<last)) return 1;
  --last;
  it += 1;
  if (it!=last || last[0]!=tuple(22,4))return 2;
  it -= 1;
  return get<0>(*(1+it)) + get<0>(*it);
}
static_assert(test() == 42);
int main(){return test();}
