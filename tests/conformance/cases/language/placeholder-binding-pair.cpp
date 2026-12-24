/* cf-test
purpose = "Repeat a placeholder across tuple decompositions."
clauses = ["basic.scope.scope", "dcl.struct.bind"]
mode = "run"
result = 42
years = [26]
*/
#include <utility>
int main() {
  auto [x, _] = std::pair{6, 0};
  auto [_, y] = std::pair{1, 7};
  return x * y;
}
