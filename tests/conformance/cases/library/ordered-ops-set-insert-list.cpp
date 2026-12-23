/* cf-test
purpose = "Insert a list while keeping only one equivalent value."
clauses = ["set.overview","associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::set<int> s;
  s.insert({22, 20, 22});
  return s.size() == 2 ? *s.begin() + *s.rbegin() : 1;
}
