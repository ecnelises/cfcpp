/* cf-test
purpose = "The physical end and the last selected value support indexing in both directions."
clauses = ["range.stride.overview", "range.stride.view", "range.stride.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_stride = 202207 }
*/
#include <ranges>
int main(){
  int a[] = {20,0,22};
  auto v = std::views::stride(a,2);
  static_assert(std::ranges::random_access_range<decltype(v)>);
  static_assert(!std::ranges::contiguous_range<decltype(v)>);
  auto last=v.end();
  return last[-1]+*v.begin();
}
