/* cf-test
purpose = "Check every pair of positions in a three-dimensional product including negative offsets and one-past-end."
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
 int a[]{0,1},b[]{0,1,2},c[]{0,1};
 auto z=views::cartesian_product(a,b,c);
 auto first=z.begin(), last=z.end();
 for(int i=0; i<=12; ++i){
   auto it=i+first;
   if(it-first!=i || last-it!=12-i || first-it!=-i || it-last!=i-12)return 1;
   if(it!=(last-(12-i)) || (it<last)!=(i!=12)) return 2;
   for(int j=0; j<=12; ++j){
     auto p=it;
     p+=j-i;
     if (p!=first+j || p-it!=j-i)return 3;
     if(j<12 && it[j-i] != tuple(j/6,j/2%3,j%2))return 4;
     p-=j-i;
     if(p!=it)return 5;
   }
 }
 return 42;
}
