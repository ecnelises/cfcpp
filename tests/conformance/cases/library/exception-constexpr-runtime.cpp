/* cf-test
purpose = "Runtime error diagnostics survive copy construction and copy assignment during constant evaluation."
clauses = ["runtime.error","exception","expr.const"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <stdexcept>
constexpr int check() {
  std::runtime_error x("OK");
  std::runtime_error y("gone");
  y = x;
  std::runtime_error z(y);
  return y.what()[1] == 'K' && z.what()[0] == 'O' ? 42 : 1;
}
static_assert(check() == 42);
int main() { return check(); }
