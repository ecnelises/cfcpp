/* cf-test
purpose = "The array and its element specification can be formatted in a constant expression."
clauses = ["format.range.formatter"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <format>
constexpr bool test() {
  int v[] = {1, 2, 3};
  return std::format("{::02}", v) == "[01, 02, 03]";
}
static_assert(test());
int main() { return test() ? 42 : 1; }
