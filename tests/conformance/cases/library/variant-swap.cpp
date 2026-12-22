/* cf-test
purpose = "Swapping unlike alternatives exchanges both the values and indices"
clauses = ["variant.swap"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  std::variant<int, long> a(std::in_place_index<1>, 41L), b;
  b.emplace<0>(1);
  a.swap(b);
  return std::get<0>(a) + std::get<1>(b);
}
