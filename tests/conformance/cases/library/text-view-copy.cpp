/* cf-test
purpose = "Copy a substring to an independent buffer in constant evaluation."
clauses = ["string.view.ops","expr.const"]
mode = "run"
result = 42
hosted = true
*/
#include <string_view>
constexpr bool f() {
  char x[] = "abcd";
  std::string_view v(x, x + 4);
  char y[4]{};
  return v.copy(y, 3, 1) == 3 && y[2] == 'd';
}
static_assert(f());
int main() { return f() ? 42 : 1; }
