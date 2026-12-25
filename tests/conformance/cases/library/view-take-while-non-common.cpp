/* cf-test
purpose = "Support a counted non-common input and invoke a member pointer through the sentinel."
clauses = ["range.take.while.overview", "range.take.while.view", "range.take.while.sentinel"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct Entry { bool use; int value; };
int main() {
  Entry a[]{{true, 20}, {true, 22}, {false, 40}, {true, 100}};
  auto input = std::ranges::subrange(std::counted_iterator(a, 4), std::default_sentinel);
  auto view = std::views::take_while(input, &Entry::use);
  static_assert(!std::ranges::common_range<decltype(view)>);
  int sum = 0;
  for (auto &item : view) sum += item.value;
  return sum;
}
