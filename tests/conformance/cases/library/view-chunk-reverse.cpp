/* cf-test
purpose = "A backward step from the physical end visits the shorter final group."
clauses = ["range.chunk.overview", "range.chunk.view.fwd", "range.chunk.fwd.iter"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_chunk = 202202 }
*/
#include <ranges>
int main(){
  int a[]{10, 1, 32};
  auto v = a | std::views::chunk(2);
  static_assert(std::ranges::random_access_range<decltype(v)>);
  auto i = v.end();
  return (*v.begin())[0]+(*--i)[0];
}
