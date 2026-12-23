/* cf-test
purpose = "Continue traversing a transferred set element in the destination."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::set<int> a{20}, b{22};
  auto p = a.begin();
  b.merge(a);
  if (p != b.begin())
    return 0;
  int n = *p++;
  return n + *p;
}
