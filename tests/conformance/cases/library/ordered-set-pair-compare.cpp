/* cf-test
purpose = "Deduce a descending comparator after a pair of iterators."
clauses = ["set.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <functional>
int main() {
  int a[] = {42, 20};
  std::set s(a, a + 2, std::greater<int>{});
  return *s.begin();
}
