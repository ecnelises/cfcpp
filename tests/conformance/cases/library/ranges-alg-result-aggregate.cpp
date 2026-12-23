/* cf-test
purpose = "Decompose the result of a copying algorithm into named fields."
clauses = ["algorithms.results"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int i = 42;
  std::ranges::copy_result<int *, int *> r{&i, &i};
  auto [a, b] = r;
  return *a == *b ? *b : 1;
}
