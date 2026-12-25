/* cf-test
purpose = "Conversion to the const iterator preserves the distance from the last partial group."
clauses = ["range.chunk.overview", "range.chunk.view.fwd", "range.chunk.fwd.iter"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_chunk = 202202 }
*/
#include <ranges>
struct Items : std::ranges::view_interface<Items> {
  int a[4] = {0, 1, 2, 42};
  int *begin() { return a; }
  int *end() { return a + 4; }
  const int *begin() const { return a; }
  const int *end() const { return a + 4; }
};
int main() {
  auto v = std::views::chunk(Items{}, 3);
  const auto &c = v;
  decltype(c.begin()) i = v.end();
  if (i - c.begin() != 2 || i != c.end()) return 1;
  --i;
  return (*i)[0];
}
