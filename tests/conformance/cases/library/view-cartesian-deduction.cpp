/* cf-test
purpose = "Deduce a product of reference views and compute both signed distances to the default sentinel."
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
 auto p=ranges::cartesian_product_view(a,b);
 static_assert(same_as<decltype(p), decltype(views::cartesian_product(a,b))>);
 return default_sentinel-p.begin()==6 && p.begin()-default_sentinel==-6 ? 42:0;
}
