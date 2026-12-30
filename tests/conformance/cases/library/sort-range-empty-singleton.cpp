/* cf-test
purpose = "Do not call the comparator for empty or single-element subranges."
clauses = ["sort"]
mode = "run"
result = 42
*/
#include <algorithm>
int main() {
  int i = 12, j = 0;
  auto cmp = [&](int x, int y) {
    ++j;
    return x < y;
  };
  std::sort(&i, &i, cmp);
  if (std::ranges::sort(&i + 1, &i + 1, cmp) != &i + 1)
    return 2;
  if (std::ranges::sort(&i, &i + 1, cmp) != &i + 1)
    return 3;
  return j == 0 && i == 12 ? 42 : 0;
}
