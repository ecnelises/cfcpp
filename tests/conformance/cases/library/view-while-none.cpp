/* cf-test
purpose = "The first failed predicate produces an empty prefix and an unchanged range of references."
clauses = ["range.take.while.overview", "range.drop.while.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[]{40, 99};
  auto none = [](int n) { return n < 0; };
  auto prefix = a | std::views::take_while(none);
  auto rest = a | std::views::drop_while(none);
  *rest.begin() += 2;
  return prefix.begin() == prefix.end() && rest.begin() == a && rest.end() == a + 2 ? a[0] : 0;
}
