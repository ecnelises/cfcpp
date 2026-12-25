/* cf-test
purpose = "An empty first, middle or last factor makes begin equal to end."
clauses = ["range.cartesian.view", "range.cartesian.overview", "range.cartesian.iterator"]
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
 int a[]{1,2}, b[]{4,5,6};
 auto p=views::cartesian_product(a,views::empty<int>,b);
 auto q=views::cartesian_product(views::empty<int>,a);
 auto r=views::cartesian_product(a,b,views::empty<int>);
 auto i=p.begin();
 i+=0;
 return i==p.end() && p.size()==0 && p.empty() && q.empty() && r.end()-r.begin()==0?42:1;
}
