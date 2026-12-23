/* cf-test
purpose = "Account for multiplicities when comparing multisets."
clauses = ["multiset.overview","associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::multiset<int> a{2, 3}, b{2, 2, 3};
  return a > b && a != b && b == b ? 42 : 0;
}
