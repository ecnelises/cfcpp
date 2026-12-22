/* cf-test
purpose = "Exception supports default construction, copying and a non-null diagnostic in constant evaluation."
clauses = ["exception","expr.const"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <exception>
constexpr bool f() {
  std::exception a;
  std::exception b(a);
  b = a;
  return b.what() != nullptr;
}
static_assert(f());
int main() { return f() ? 42 : 0; }
