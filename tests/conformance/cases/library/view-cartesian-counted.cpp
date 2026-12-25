/* cf-test
purpose = "A sized random access first factor produces a common product from a distinct underlying sentinel."
clauses = ["range.cartesian.view", "range.cartesian.iterator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_cartesian_product = 202207 }
*/
#include <ranges>
#include <utility>
using namespace std;
int main(){
 int a[]{20,22}, b[]{0,1,2};
 auto s=ranges::subrange(counted_iterator(a,2), default_sentinel);
 auto p=views::cartesian_product(s,b);
 static_assert(ranges::common_range<decltype(p)>);
 return p.end()-p.begin()==6 && get<0>(*--p.end())==22 ? 42 : 0;
}
