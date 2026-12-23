/* cf-test
purpose = "An unreachable sentinel still permits a finite prefix"
clauses = ["range.take.overview","range.take.sentinel"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int n = 0;
  for (int i : std::views::iota(13) | std::views::take(3))
    n += i;
  return n;
}
