/* cf-test
purpose = "Acquire both endpoints without evaluating the predicate, then test only the current position."
clauses = ["range.take.while.overview", "range.take.while.view", "range.take.while.sentinel"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int calls = 0;
struct Less {
  int bound;
  bool operator()(int n) const { ++calls; return n < bound; }
};
int main() {
  int a[]{20, 22, 100};
  const std::ranges::take_while_view v(a, Less{30});
  auto i = v.begin();
  auto end = v.end();
  if (calls || end.base() != a + 3 || v.pred().bound != 30) return 1;
  int total = 0;
  for (; i != end; ++i) total += *i;
  return calls == 3 && i == a + 2 && v.base().begin() == a ? total : 2;
}
