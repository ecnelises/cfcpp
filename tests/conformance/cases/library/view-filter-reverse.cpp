/* cf-test
purpose = "Search in reverse through skipped elements with both decrement forms."
clauses = ["range.filter.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {13, 20, 1, 22, 19};
  auto v = a | std::views::filter([](int i) { return i % 2 == 0; });
  auto end = v.end();
  --end;
  auto last = end--;
  return end == v.begin() ? *last + *end : 1;
}
