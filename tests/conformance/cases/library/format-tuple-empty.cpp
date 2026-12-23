/* cf-test
purpose = "An empty tuple retains alignment and fill."
clauses = ["format.tuple"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
#include <tuple>
static_assert(std::formattable<std::tuple<>, char>);
int main() {
  std::tuple<> t;
  return std::format("{:*>4}", t) == "**()" ? 42 : 1;
}
