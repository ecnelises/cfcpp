/* cf-test
purpose = "Preserve the final empty field even after the trailing delimiter."
clauses = ["range.lazy.split.overview", "range.lazy.split.view", "range.lazy.split.outer", "range.lazy.split.outer.value", "range.lazy.split.inner"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{20, 0, 19, 0};
  int n = 0;
  for (auto field : a | std::views::lazy_split(0)) {
    ++n;
    for (int x : field) n += x;
  }
  return n;
}
