/* cf-test
purpose = "Insert an iterator range with repeated values."
clauses = ["multiset.overview","associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::multiset<int> s{1};
  int a[] = {20, 1, 22};
  s.insert(a, a + 3);
  return s.count(1) == 2 ? *s.find(20) + *s.find(22) : 0;
}
