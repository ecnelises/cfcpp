/* cf-test
purpose = "Insert a move-only smart pointer without leaving another owner"
clauses = ["back.inserter","back.insert.iter.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <vector>
#include <memory>
int main() {
  std::vector<std::unique_ptr<int>> v;
  auto p = std::make_unique<int>(42);
  auto out = std::back_inserter(v);
  *out = std::move(p);
  return p ? 0 : *v.front();
}
