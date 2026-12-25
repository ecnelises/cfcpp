/* cf-test
purpose = "An unsized forward inner range supports restart without subtracting iterators."
clauses = ["range.cartesian.iterator", "range.cartesian.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_cartesian_product = 202207 }
*/
#include <ranges>
#include <forward_list>
#include <utility>
using namespace std;
int main(){
 int a[]{8,10}; forward_list<int> b{1,2};
 auto p=views::cartesian_product(a,b);
 static_assert(ranges::forward_range<decltype(p)>);
 static_assert(!ranges::bidirectional_range<decltype(p)>);
 static_assert(!ranges::sized_range<decltype(p)>);
 int count=0;
 for(auto [x,y]:p) count+=x+y;
 return count;
}
