/* cf-test
purpose = "Erase all keys equivalent to the argument."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::multiset<int> s{22, 1, 20, 1, 1};
  auto n = s.erase(1);
  return n == 3 && s.size() == 2 ? *s.begin() + *s.rbegin() : 1;
}
