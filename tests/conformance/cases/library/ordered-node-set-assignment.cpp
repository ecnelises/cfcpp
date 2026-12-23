/* cf-test
purpose = "Release the old node on move assignment."
clauses = ["container.node.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <utility>
int main() {
  std::set<int> s{9, 42};
  auto a = s.extract(9);
  auto b = s.extract(42);
  a = std::move(b);
  return !b ? a.value() : 0;
}
