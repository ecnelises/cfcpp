/* cf-test
purpose = "Modify the mapped value through a const node handle."
clauses = ["container.node.observers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> x{{1, 20}};
  const auto h = x.extract(1);
  h.mapped() += 22;
  return h.mapped();
}
