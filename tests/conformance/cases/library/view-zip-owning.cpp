/* cf-test
purpose = "An owning input prevents the zip from being borrowed."
clauses = ["ranges.syn", "range.zip.view", "range.zip.sentinel"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
#include <vector>
int main(){
  auto z = std::views::zip(std::vector<int>{20,22},std::views::iota(1));
  static_assert(!std::ranges::borrowed_range<decltype(z)>);
  int sum=0;
  for(auto [n,i]: z) sum+=n;
  return sum;
}
