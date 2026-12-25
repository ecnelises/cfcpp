/* cf-test
purpose = "Concatenation owns moved containers and yields references to their elements."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
#include <vector>
int main() {
  auto v = std::views::concat(std::vector<int>{20}, std::vector<int>{21});
  ++v[1];
  return v[0] + v[1];
}
