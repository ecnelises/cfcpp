/* cf-test
purpose = "Combine a single-pass stream range with an array without copying the input iterator."
clauses = ["range.zip.sentinel", "range.zip.view", "range.zip.iterator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
#include <sstream>
int main(){
  int a[]{18,20,22}; std::istringstream s("1 3");
  auto z=std::views::zip(a,std::views::istream<int>(s));
  static_assert(std::ranges::input_range<decltype(z)>);
  static_assert(!std::ranges::forward_range<decltype(z)>);
  int sum=0;
  for(auto [x,y] : z) sum+=x+y;
  return sum;
}
