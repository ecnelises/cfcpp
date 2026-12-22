/* cf-test
purpose = "Explicit initializer lists construct and replace a vector alternative"
clauses = ["variant.mod"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
#include <vector>
int main() {
  std::variant<int, std::vector<int>> x(std::in_place_index<1>, {1, 2, 3});
  x.emplace<std::vector<int>>({40, 2});
  auto &v = std::get<1>(x);
  return v[0] + v[1];
}
