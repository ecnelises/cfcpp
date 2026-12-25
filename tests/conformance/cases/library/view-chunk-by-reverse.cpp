/* cf-test
purpose = "A backwards traversal applies an asymmetric predicate in source order."
clauses = ["range.chunk.by.overview", "range.chunk.by.iter"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
*/
#include <ranges>
int main() {
  int a[]{1, 3, 7, 2, 5, 0};
  auto v = a | std::views::chunk_by([](int x, int y) { return x < y; });
  auto i = v.end();
  auto tail = *--i;
  auto middle = *--i;
  auto saved = i--;
  return tail.size() == 1 && middle.size() == 2 && (*saved).front() == 2 &&
         (*i).size() == 3 && i == v.begin() ? 42 : 1;
}
