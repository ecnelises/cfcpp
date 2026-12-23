/* cf-test
purpose = "Return valid iterators from both paths of hinted insert_or_assign."
clauses = ["map.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> m{{1, 3}};
  auto p = m.insert_or_assign(m.end(), 1, 22);
  auto q = m.insert_or_assign(m.cbegin(), 0, 20);
  return p->second + q->second;
}
