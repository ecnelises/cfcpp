/* cf-test
purpose = "Combine the three quantifiers including an empty range."
clauses = ["alg.all.of","alg.any.of","alg.none.of"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {40, 2, 9};
  auto even = [](int i) { return i % 2 == 0; };
  return !std::ranges::all_of(a, even) && std::ranges::any_of(a, even) &&
                 std::ranges::none_of(a, a, even)
             ? 42
             : 1;
}
