/* cf-test
purpose = "Preserve two separate aggregates with no contained elements."
clauses = ["array.overview", "array.zero"]
mode = "run"
result = 42
*/
#include <array>
int main() {
  std::array<std::array<int, 0>, 2> a = {{{{}}, {{}}}};
  return a[0].empty() && a[1].empty() ? 42 : 1;
}
