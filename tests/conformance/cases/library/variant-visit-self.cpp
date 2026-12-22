/* cf-test
purpose = "Member visitation supports result conversion on a const rvalue"
clauses = ["variant.visit"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <variant>
int main() {
  const std::variant<int, long> v = 42L;
  return std::move(v).visit<int>([](auto &&n) { return n; });
}
