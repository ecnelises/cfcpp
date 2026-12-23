/* cf-test
purpose = "Deduce the map allocator from the third argument."
clauses = ["map.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <memory>
#include <utility>
int main() {
  std::pair<int, int> p[] = {{1, 42}, {2, 21}};
  std::map m(p, p + 2, std::allocator<std::pair<const int, int>>{});
  return m.at(1);
}
