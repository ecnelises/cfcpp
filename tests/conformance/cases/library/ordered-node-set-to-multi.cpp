/* cf-test
purpose = "Transfer a unique set node into a multiset with an equivalent key."
clauses = ["container.node.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::set<int> s{21};
  std::multiset<int> m{21};
  auto p = m.insert(s.extract(21));
  return m.count(21) == 2 ? *p + *m.begin() : 0;
}
