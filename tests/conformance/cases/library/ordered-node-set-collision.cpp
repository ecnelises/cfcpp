/* cf-test
purpose = "Preserve ownership in the node returned after a collision."
clauses = ["container.insert.return"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <utility>
int main() {
  std::set<int> a{20}, b{20};
  auto h = a.extract(a.begin());
  auto r = b.insert(std::move(h));
  if (r.inserted || !r.node || *r.position != 20)
    return 1;
  r.node.value() = 22;
  auto p = b.insert(std::move(r.node));
  return p.inserted ? *p.position + *b.begin() : 2;
}
