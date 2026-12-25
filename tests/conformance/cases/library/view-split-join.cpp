/* cf-test
purpose = "A joined split traverses exactly the non-delimiter elements."
clauses = ["range.split.overview", "range.split.view", "range.split.iterator", "range.join.overview"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{0, 10, 11, 0, 0, 21, 0};
  auto v = a | std::views::split(0) | std::views::join;
  int n = 0;
  for (int x : v) n += x;
  return n;
}
