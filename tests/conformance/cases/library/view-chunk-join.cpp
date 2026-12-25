/* cf-test
purpose = "Chunk and join preserve order and reference identity in a composed range adaptor."
clauses = ["range.chunk.overview", "range.chunk.view.fwd", "range.join.overview"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_chunk = 202202 }
*/
#include <ranges>
int main() {
  int a[]{11, 8, 10, 9, 4};
  auto flattened = std::views::chunk(2) | std::views::join;
  int sum = 0;
  for (int &n : a | flattened) sum += n;
  return sum;
}
