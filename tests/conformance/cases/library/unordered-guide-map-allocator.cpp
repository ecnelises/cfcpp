/* cf-test
purpose = "Distinguish the allocator from the hash argument."
clauses = ["unord.map.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
#include <utility>
#include <memory>
int main() {
  std::pair<int, int> a[] = {{1, 20}, {2, 22}};
  std::unordered_map m(a, a + 2, 9,
                       std::allocator<std::pair<const int, int>>{});
  return m[1] + m[2];
}
