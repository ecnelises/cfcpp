/* cf-test
purpose = "Filter key-value pairs by key."
clauses = ["map.erasure"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> m{{1, 20}, {2, 2}, {3, 22}};
  auto n = std::erase_if(m, [](const auto &p) { return p.first == 2; });
  return n == 1 ? m.at(1) + m.at(3) : 1;
}
