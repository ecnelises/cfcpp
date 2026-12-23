/* cf-test
purpose = "Compare and hash equal logical sequences after different allocation histories."
clauses = ["vector.bool","unord.hash"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
#include <functional>
int main() {
  std::vector<bool> a{0, 1, 1}, b{1}, c{0, 1, 1};
  a.resize(70, true);
  a.resize(3);
  std::hash<std::vector<bool>> h;
  return a < b && c == a && a != b && h(a) == h(c) ? 42 : 1;
}
