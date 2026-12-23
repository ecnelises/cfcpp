/* cf-test
purpose = "Keep the duplicate values that pass a predicate."
clauses = ["multiset.erasure"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::multiset<int> s{1, 21, 21, 2};
  auto n = std::erase_if(s, [](int x) { return x != 21; });
  return n == 2 ? *s.begin() + *s.rbegin() : 1;
}
