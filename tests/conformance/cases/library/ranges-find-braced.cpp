/* cf-test
purpose = "Deduce a braced search value from the projected value type."
clauses = ["alg.find","alg.count","alg.contains"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <algorithm>
#include <type_traits>
#include <utility>
struct I {
  int k;
  friend bool operator==(I, I) = default;
};
struct S {
  I i;
};
int main() {
  S a[] = {{{40}}, {{2}}};
  auto p = std::ranges::find(a, {40}, &S::i);
  return std::ranges::contains(a, {2}, &S::i)
             ? p->i.k + std::ranges::count(a, {2}, &S::i) + 1
             : 1;
}
