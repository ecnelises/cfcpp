/* cf-test
purpose = "A const alternative blocks copy assignment yet supports replacement"
clauses = ["variant.mod","variant.assign"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  std::variant<const int, long> v(std::in_place_index<0>, 41);
  static_assert(!std::is_copy_assignable_v<decltype(v)>);
  return v.emplace<0>(42);
}
