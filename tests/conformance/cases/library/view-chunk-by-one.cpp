/* cf-test
purpose = "The only element of a singleton range forms one chunk."
clauses = ["range.chunk.by.overview", "range.chunk.by.iter"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
*/
#include <ranges>
int main() {
  int a[]{42};
  auto v = a | std::views::chunk_by([](int, int) { return false; });
  auto i = v.begin();
  auto only = *i++;
  return i == v.end() && only.size() == 1 ? only.front() : 1;
}
