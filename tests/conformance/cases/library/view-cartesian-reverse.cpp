/* cf-test
purpose = "Step backwards through a product of bidirectional lists, borrowing from the previous factor."
clauses = ["range.cartesian.iterator", "range.cartesian.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_cartesian_product = 202207 }
*/
#include <ranges>
#include <list>
#include <utility>
using namespace std;
int main(){
 list<int> a{8,10}, b{1,2};
 auto p=views::cartesian_product(a,b);
 static_assert(ranges::bidirectional_range<decltype(p)>);
 static_assert(!ranges::random_access_range<decltype(p)>);
 int count=0;
 auto it=p.end();
 while(it!=p.begin()) {
   auto [x,y]=*--it;
   count+=x+y;
 }
 return count;
}
