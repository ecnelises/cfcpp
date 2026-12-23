/* cf-test
purpose = "Keep copies independent after insertion and erasure."
clauses = ["set.cons","container.requirements.general"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::set<int> a{20, 22};
  auto b = a;
  a.clear();
  std::set<int> c{3};
  c = b;
  b.erase(22);
  return c.size() == 2 ? *c.begin() + *c.rbegin() : 0;
}
