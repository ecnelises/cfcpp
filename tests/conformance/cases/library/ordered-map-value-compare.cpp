/* cf-test
purpose = "Compare mapped pairs exclusively by key."
clauses = ["map.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> m{{1, 42}, {2, 21}};
  auto comp = m.value_comp();
  return comp(*m.begin(), *m.rbegin()) ? m.begin()->second : 1;
}
