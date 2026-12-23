/* cf-test
purpose = "Return empty end subranges for an absent pattern."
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
  int b[] = {40, 2};
  auto x = std::ranges::search(a, b);
  auto y = std::ranges::find_end(a, b);
  return x.empty() && y.empty() && x.begin() == a + 2 && y.begin() == a + 2 ? 42
                                                                            : 1;
}
