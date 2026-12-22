/* cf-test
purpose = "Swapping a string and an integer transfers ownership of the string"
clauses = ["variant.swap","variant.specalg"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
#include <string>
int main() {
  std::variant<int, std::string> a = 42, b = "world";
  std::swap(a, b);
  if (std::get<std::string>(a) != "world")
    return 0;
  return std::get<int>(b);
}
