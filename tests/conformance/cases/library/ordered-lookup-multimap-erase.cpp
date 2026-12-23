/* cf-test
purpose = "Remove an equivalence class from a multimap."
clauses = ["associative.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::multimap<int, int> m{{1, 9}, {2, 20}, {1, 2}, {3, 22}};
  int n = m.erase(1);
  return n == 2 ? m.begin()->second + m.rbegin()->second : 1;
}
