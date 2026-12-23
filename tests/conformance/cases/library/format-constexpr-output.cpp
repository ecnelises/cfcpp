/* cf-test
purpose = "Integer, text and wide output sizes are available during constant evaluation."
clauses = ["format.functions", "format.formatter.spec"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <format>
constexpr bool test() {
  auto s = std::format("{} {:x} {:^5}", 42, 42, "abc");
  return s == "42 2a  abc ";
}
static_assert(test());
static_assert(std::formatted_size(L"{:03}", 5) == 3);
int main() { return 42; }
