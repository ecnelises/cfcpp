/* cf-test
purpose = "Initialize a sorted set from a braced sequence with duplicate keys."
clauses = ["set.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::set<int> s{22, 20, 22};
  return s.size() == 2 ? *s.begin() + *s.rbegin() : 1;
}
