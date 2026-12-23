/* cf-test
purpose = "Change an extracted set value before reinsertion."
clauses = ["container.node.observers"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <utility>
int main() {
  std::set<int> s{1, 42};
  auto h = s.extract(1);
  if (!h || h.value() != 1 || s.size() != 1)
    return 1;
  h.value() = 22;
  auto r = s.insert(std::move(h));
  return r.inserted && !r.node && !h ? *r.position + 20 : 0;
}
