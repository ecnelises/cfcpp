/* cf-test
purpose = "Do not consume a unique pointer on duplicate try_emplace."
clauses = ["map.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <utility>
#include <memory>
int main() {
  std::map<int, std::unique_ptr<int>> m;
  auto p = std::make_unique<int>(22);
  m.try_emplace(1, std::make_unique<int>(20));
  auto r = m.try_emplace(1, std::move(p));
  return !r.second && p ? *m.at(1) + *p : 1;
}
