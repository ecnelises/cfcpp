/* cf-test
purpose = "Locate the first and last of two overlapping matches."
clauses = ["alg.search","alg.find.end"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
constexpr int f() {
  int a[] = {2, 40, 2, 40, 2};
  int b[] = {2, 40, 2};
  auto first = std::ranges::search(a, b);
  auto last = std::ranges::find_end(a, b);
  return first.begin() == a && first.end() == a + 3 && last.begin() == a + 2 &&
                 last.end() == a + 5
             ? *first.begin() + last[1]
             : 1;
}
static_assert(f() == 42);
int main() { return f(); }
