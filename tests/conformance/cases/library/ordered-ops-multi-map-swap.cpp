/* cf-test
purpose = "Exchange a multimap with an empty one and retain an iterator."
clauses = ["multimap.overview","container.requirements.general"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <utility>
int main() {
  std::multimap<int, int> a{{1, 20}, {1, 22}}, b;
  auto p = a.begin();
  std::swap(a, b);
  return p == b.begin() && a.empty() ? p->second + b.rbegin()->second : 1;
}
