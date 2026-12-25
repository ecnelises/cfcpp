/* cf-test
purpose = "Preserve a trailing empty field starting in C++23."
clauses = ["range.split.overview", "range.split.view"]
mode = "run"
result = 42
hosted = true
[cxx20]
result = 41
*/
#include <ranges>
int main() {
  int a[]{20, 0, 19, 0};
  int n = 0;
  for (auto field : a | std::views::split(0)) {
    ++n;
    for (int x : field) n += x;
  }
  return n;
}
