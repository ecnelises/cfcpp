/* cf-test
purpose = "A moved owning view retains the underlying elements and does not borrow them."
clauses = ["range.enumerate.overview", "range.enumerate.view", "range.enumerate.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_enumerate = 202302 }
*/
#include <ranges>
#include <vector>
int main() {
  auto v = std::vector<int>{20, 22} | std::views::enumerate;
  static_assert(!std::ranges::borrowed_range<decltype(v)>);
  auto b = std::move(v).base();
  return b.front() + b.back();
}
