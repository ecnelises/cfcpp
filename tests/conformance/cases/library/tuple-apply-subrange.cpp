/* cf-test
purpose = "apply sees subrange accessors even when tuple was included first"
clauses = ["tuple.apply", "range.subrange"]
mode = "run"
result = 42
hosted = true
*/
#include <tuple>
#include <ranges>

int main() {
  int a[]{40, 2};
  std::ranges::subrange s(a, a + 2);
  return std::apply([](int *first, int *last) {
    return *first + *(last - 1);
  }, s);
}
