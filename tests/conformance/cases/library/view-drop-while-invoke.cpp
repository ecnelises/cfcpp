/* cf-test
purpose = "Use a pointer to data member as a prefix predicate without filtering the remaining suffix."
clauses = ["range.drop.while.overview", "range.drop.while.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct Entry { bool skip; int value; };
int main() {
  Entry a[]{{true, 1}, {false, 20}, {true, 22}};
  auto v = a | std::views::drop_while(&Entry::skip);
  int sum = 0;
  for (auto &e : v) sum += e.value;
  return sum;
}
