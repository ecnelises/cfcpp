/* cf-test
purpose = "Project the same data member for lookup and counting."
clauses = ["alg.find","alg.count"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
struct S {
  int n;
};
int main() {
  S a[] = {{2}, {40}, {2}};
  auto i = std::ranges::find(a, 40, &S::n);
  return i->n + std::ranges::count(a, 2, &S::n);
}
