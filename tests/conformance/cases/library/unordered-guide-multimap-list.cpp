/* cf-test
purpose = "Deduce a multimap from pairs with repeated keys."
clauses = ["unord.multimap.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
#include <utility>
int main() {
  std::unordered_multimap m{std::pair{1, 20}, std::pair{1, 22}};
  return m.count(1) == 2 ? 42 : 1;
}
