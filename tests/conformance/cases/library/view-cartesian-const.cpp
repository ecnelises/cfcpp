/* cf-test
purpose = "Convert a mutable product iterator into the const-view iterator."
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
 auto p=views::cartesian_product(views::single(40),views::single(2));
 auto first=p.begin();
 auto it=as_const(p).begin();
 it=first;
 auto [x,y]=*it;
 return x+y;
}
