/* cf-test
purpose = "For forward-only common bases any matching end iterator terminates the zip."
clauses = ["range.zip.iterator", "range.zip.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <forward_list>
#include <ranges>
int main(){
  int a[]{18,20,22};
  std::forward_list<int> b{1,3};
  auto z=std::views::zip(a,b);
  static_assert(std::ranges::common_range<decltype(z)>);
  static_assert(std::ranges::forward_range<decltype(z)>);
  int sum=0;
  for(auto [x,y] : z) sum+=x+y;
  return sum;
}
