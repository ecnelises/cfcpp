/* cf-test
purpose = "A zip of two bidirectional common ranges can need a separate sentinel."
clauses = ["range.zip.sentinel", "range.zip.iterator", "range.zip.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <list>
#include <ranges>
int main(){
  int a[]{18,20,22};
  std::list<int> b{1,3};
  auto z=std::views::zip(a,b);
  static_assert(!std::ranges::common_range<decltype(z)>);
  static_assert(std::ranges::bidirectional_range<decltype(z)>);
  auto it=z.begin();
  int sum=0;
  while(it!=z.end()){
    auto [x,y]=*it++;
    sum+=x+y;
  }
  --it;
  return std::get<0>(*it)==20?sum:0;
}
