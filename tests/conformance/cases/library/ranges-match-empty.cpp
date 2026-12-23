/* cf-test
purpose = "Choose initial and final empty matches for an empty pattern."
clauses = ["alg.search","alg.find.end"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
int main() {
  int a[] = {2, 40};
  auto x = std::ranges::search(a, a + 2, a, a);
  auto y = std::ranges::find_end(a, a + 2, a, a);
  return x.begin() == a && x.empty() && y.begin() == a + 2 && y.empty() ? 42
                                                                        : 1;
}
