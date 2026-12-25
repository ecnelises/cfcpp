/* cf-test
purpose = "Product iterator move and swap act on underlying elements, including shared references."
clauses = ["range.cartesian.iterator"]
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
 int a[]{20,22},b[]{11,31};
 auto p=views::cartesian_product(a,b);
 auto it=p.begin();
 static_assert(same_as<decltype(ranges::iter_move(it)),tuple<int&&,int&&>>);
 ranges::iter_swap(it,p.end()-1);
 if(a[0]!=22 || b[0]!=31 || a[1]!=20 || b[1]!=11) return 1;
 return get<0>(p[1])+get<0>(p[2]);
}
