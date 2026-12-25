/* cf-test
purpose = "Class template deduction wraps an array lvalue, exposes the stored predicate and permits extracting the base by copy or move."
clauses = ["range.take.while.view", "range.drop.while.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct Pred {
  int limit;
  constexpr bool operator()(int n) const { return n < limit; }
};
int main() {
  int a[] = {20, 22};
  std::ranges::take_while_view left(a, Pred{21});
  std::ranges::drop_while_view right(a, Pred{21});
  const auto &source = left;
  auto copy = source.base();
  if (source.pred().limit != 21 || right.pred().limit != 21) return 1;
  auto moved = std::move(right).base();
  return *copy.begin() + moved.begin()[1];
}
