/* cf-test
purpose = "Exchange a map node with an empty handle."
clauses = ["container.node.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> x{{1, 42}};
  auto n = x.extract(1);
  decltype(n) m;
  swap(n, m);
  return !n && m ? m.mapped() : 0;
}
