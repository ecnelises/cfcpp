/* cf-test
purpose = "Move-deduce a map with an allocator argument."
clauses = ["unord.map.cnstr"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
#include <utility>
#include <memory>
int main() {
  std::unordered_map<int, int> m{{1, 42}};
  std::unordered_map n(std::move(m),
                       std::allocator<std::pair<const int, int>>{});
  return n.at(1);
}
