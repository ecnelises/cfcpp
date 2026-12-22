/* cf-test
purpose = "Deduced reference results retain the identity of the visited object"
clauses = ["variant.visit"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  std::variant<int, int> x(std::in_place_index<1>, 40);
  std::visit([](int &a) -> int & { return a; }, x) += 2;
  return std::get<1>(x);
}
