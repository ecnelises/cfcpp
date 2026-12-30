/* cf-test
purpose = "Move an empty array of unique owners."
clauses = ["array.zero"]
mode = "run"
result = 42
*/
#include <array>
#include <memory>
#include <utility>
int main() {
  std::array<std::unique_ptr<int>, 0> a{{}};
  auto b = std::move(a);
  return b.empty() ? 42 : 0;
}
