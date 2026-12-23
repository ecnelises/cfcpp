/* cf-test
purpose = "Distinguish insertion from assignment in the result flag."
clauses = ["map.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> m;
  int k = 1;
  auto a = m.insert_or_assign(k, 20);
  auto b = m.insert_or_assign(1, 42);
  return a.second && !b.second && a.first == b.first ? m.at(1) : 0;
}
