/* cf-test
purpose = "Dropping one element shifts indexing into the remaining suffix"
clauses = ["range.drop.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[]{3, 40, 2};
  auto v = std::views::drop(a, 1);
  return v[0] + v[1];
}
