/* cf-test
purpose = "Retain both mapped values for equivalent keys."
clauses = ["multimap.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::multimap<int, int> m;
  m.emplace(1, 20);
  m.emplace(1, 22);
  return m.count(1) == 2 ? m.begin()->second + m.rbegin()->second : 0;
}
