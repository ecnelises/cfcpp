/* cf-test
purpose = "Preserve exclusive ownership and pointee address through extraction."
clauses = ["container.node.observers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <utility>
#include <memory>
int main() {
  std::map<int, std::unique_ptr<int>> a, b;
  a.try_emplace(1, std::make_unique<int>(42));
  auto p = a.begin()->second.get();
  auto h = a.extract(1);
  h.key() = 2;
  b.insert(std::move(h));
  return b.at(2).get() == p ? *p : 1;
}
