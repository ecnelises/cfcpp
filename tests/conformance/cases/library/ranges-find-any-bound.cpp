/* cf-test
purpose = "Respect the predicate application bound for a nonempty range."
clauses = ["alg.any.of"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {1, 2, 3, 4};
  int n = 0;
  bool yes = std::ranges::any_of(a, [&](int i) {
    ++n;
    return i == 2;
  });
  return yes && n > 0 && n <= 4 ? 42 : 1;
}
