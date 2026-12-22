/* cf-test
purpose = "Index emplacement replaces an earlier value of a distinct alternative"
clauses = ["variant.mod","variant.status"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  std::variant<int, long, char> x;
  x.emplace<1>(42);
  return std::get<1>(x);
}
