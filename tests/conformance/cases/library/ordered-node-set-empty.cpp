/* cf-test
purpose = "Return end and no insertion for an empty handle."
clauses = ["container.insert.return"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <utility>
int main() {
  std::set<int> s{1, 2};
  auto h = s.extract(42);
  auto r = s.insert(std::move(h));
  return !r.inserted && r.position == s.end() && r.node.empty() ? 42 : 1;
}
