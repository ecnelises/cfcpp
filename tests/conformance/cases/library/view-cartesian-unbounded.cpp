/* cf-test
purpose = "Use random access in a product of an unbounded outer view with a sized inner range."
clauses = ["range.cartesian.iterator", "range.cartesian.view"]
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
 int b[]{0,2};
 auto p=views::cartesian_product(views::iota(8),b);
 static_assert(!ranges::common_range<decltype(p)>);
 static_assert(ranges::random_access_range<decltype(p)>);
 auto [x,y]=p[65];
 return x+y;
}
