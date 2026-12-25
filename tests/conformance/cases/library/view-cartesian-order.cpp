/* cf-test
purpose = "The last factor advances fastest and the product preserves references to all factors."
clauses = ["range.cartesian.view", "range.cartesian.iterator", "range.cartesian.overview"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_cartesian_product = 202207 }
*/
#include <ranges>
#include <utility>
using namespace std;
constexpr int test(){
  int a[]{1,2}, b[]{10,20,30}, c[]{100,200};
  auto product=views::cartesian_product(a,b,c);
  static_assert(ranges::random_access_range<decltype(product)>);
  static_assert(ranges::sized_range<decltype(product)>);
  static_assert(!ranges::borrowed_range<decltype(product)>);
  static_assert(same_as<ranges::range_reference_t<decltype(product)>, tuple<int&,int&,int&>>);
  auto first=product.begin(), last=product.end();
  if (last-first != 12 || first-last != -12 || product.size()!=12) return 1;
  int n=0;
  for(auto [x,y,z] : product) {
    if(x!=a[n/6] || y!=b[n/2%3] || z!=c[n%2]) return 2;
    if(product[n] != tuple(x,y,z))return 3;
    ++n;
  }
  return n+30;
}
static_assert(test()==42);
int main(){return test();}
