/* cf-test
purpose = "Exchange two occupied set node handles through ADL."
clauses = ["container.node.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::set<int> s{20, 22};
  auto a = s.extract(20);
  auto b = s.extract(22);
  swap(a, b);
  return a.value() == 22 ? a.value() + b.value() : 0;
}
