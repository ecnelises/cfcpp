/* cf-test
purpose = "Tuple fields request debug presentation from character and string formatters."
clauses = ["format.tuple", "format.string.escaped"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
#include <tuple>
int main() {
  auto t = std::tuple{42, 'x', std::string("yes")};
  return std::format("{}", t) == "(42, 'x', \"yes\")" ? 42 : 1;
}
