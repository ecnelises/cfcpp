/* cf-test
purpose = "Filter individual mapped values among equivalent keys."
clauses = ["multimap.erasure"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::multimap<int, int> m{{1, 20}, {1, 2}, {1, 22}};
  auto n = std::erase_if(m, [](auto p) { return p.second == 2; });
  return n == 1 ? m.begin()->second + m.rbegin()->second : 1;
}
