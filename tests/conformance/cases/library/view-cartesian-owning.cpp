/* cf-test
purpose = "Own a temporary container and keep the product dependent on its parent."
clauses = ["range.cartesian.view", "range.cartesian.overview"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_cartesian_product = 202207 }
*/
#include <ranges>
#include <vector>
#include <utility>
using namespace std;
int main(){
 auto p = views::cartesian_product(vector<int>{20,22},views::single(1));
 static_assert(!ranges::borrowed_range<decltype(p)>);
 int total=0;for(auto [x,y]:p)total+=x*y;
 return total;
}
