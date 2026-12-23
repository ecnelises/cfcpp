/* cf-test
purpose = "Recompute the distance after moving a sized endpoint"
clauses = ["range.subrange.access"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
int main() {
  int a[]{1, 2, 41};
  r::subrange s(a, a + 3, 3u);
  s.advance(2);
  return s.size() + s.front();
}
