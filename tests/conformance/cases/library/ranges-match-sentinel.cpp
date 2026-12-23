/* cf-test
purpose = "Find a match ending exactly at a distinct sentinel."
clauses = ["alg.search"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
struct End {
  int *p;
  friend bool operator==(int *i, End e) { return i == e.p; }
};
int main() {
  int a[] = {2, 40, 2}, b[] = {40, 2};
  auto r = std::ranges::search(a, End{a + 3}, b, End{b + 2});
  return r.begin() == a + 1 && r.end() == a + 3 ? r[0] + r[1] : 1;
}
