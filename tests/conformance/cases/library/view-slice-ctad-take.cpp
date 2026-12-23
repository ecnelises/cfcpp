/* cf-test
purpose = "Deducing take_view from an array uses a reference view"
clauses = ["range.take.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[]{40, 2, 3};
  std::ranges::take_view v(a, 2);
  return v.front() + v.size();
}
