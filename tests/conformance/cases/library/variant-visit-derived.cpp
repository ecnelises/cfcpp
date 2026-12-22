/* cf-test
purpose = "A public unambiguous variant base is recognized by visitation"
clauses = ["variant.visit"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <variant>
struct Sub : std::variant<int, char> {};
int main() {
  Sub s;
  s.emplace<0>(42);
  return std::visit([](auto a) { return int(a); }, s);
}
