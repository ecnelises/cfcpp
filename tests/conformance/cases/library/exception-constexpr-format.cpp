/* cf-test
purpose = "The format error constructor retains its diagnostic during constant evaluation."
clauses = ["format.error","expr.const"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <format>
constexpr int test() {
  std::format_error e("42");
  return e.what()[0] == '4' ? 42 : 0;
}
static_assert(test() == 42);
int main() { return test(); }
