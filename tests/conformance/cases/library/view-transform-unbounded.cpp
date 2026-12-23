/* cf-test
purpose = "Limit an infinite transformed sequence with a following take adaptor."
clauses = ["range.transform.overview","range.take"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int main() {
  auto v = std::views::iota(1) |
           std::views::transform([](int x) { return x * 7; }) |
           std::views::take(3);
  int n = 0;
  for (int i : v)
    n += i;
  return n;
}
