/* cf-test
purpose = "Use a single-pass stream as the first range and a default sentinel to stop."
clauses = ["range.cartesian.iterator", "range.cartesian.view", "range.cartesian.overview"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_cartesian_product = 202207 }
*/
#include <ranges>
#include <sstream>
#include <utility>
using namespace std;
int main(){
 istringstream in("8 10");
 int b[]{1,2};
 auto p=views::cartesian_product(views::istream<int>(in),b);
 static_assert(ranges::input_range<decltype(p)>);
 static_assert(!ranges::forward_range<decltype(p)>);
 static_assert(!ranges::common_range<decltype(p)>);
 int count=0;
 for(auto [x,y]:p) count+=x+y;
 return count;
}
