/* cf-test
purpose = "An rvalue container transfers its elements to a chunk view."
clauses = ["range.chunk.by.overview", "range.chunk.by.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
*/
#include <ranges>
#include <vector>
int main() {
  auto v = std::views::chunk_by(std::vector<int>{18, 24, 1},
                               [](int x, int y) { return x < y; });
  auto first = *v.begin();
  int sum = first.front() + first.back();
  auto base = std::move(v).base();
  return base.size() == 3 ? sum : 1;
}
