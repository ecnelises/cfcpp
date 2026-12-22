/* cf-test
purpose = "An index disambiguates repeated alternatives across a trivial copy assignment"
clauses = ["variant.get","variant.ctor","variant.assign"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  std::variant<int, int> a(std::in_place_index<1>, 42);
  std::variant<int, int> b;
  b = a;
  return std::get<1>(b);
}
