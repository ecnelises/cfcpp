/* cf-test
purpose = "A chunk exposes the original elements and survives the next outer increment on a forward base."
clauses = ["range.chunk.overview", "range.chunk.view.fwd", "range.chunk.fwd.iter"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_chunk = 202202 }
*/
#include <ranges>
int main() {
  int a[]{0, 1, 2, 22};
  auto v = a | std::views::chunk(2);
  auto i = v.begin();
  auto first = *i++;
  auto second = *i;
  first[0] = 20;
  second[0] = second[1];
  return a[0] + a[2];
}
