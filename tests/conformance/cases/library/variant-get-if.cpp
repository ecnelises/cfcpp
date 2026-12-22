/* cf-test
purpose = "Get_if selects a pointer to a matching alternative without throwing"
clauses = ["variant.get"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
int main() {
  std::variant<int, long> a(std::in_place_index<1>, 42L);
  std::variant<int, long> b = a;
  return *std::get_if<long>(&b);
}
