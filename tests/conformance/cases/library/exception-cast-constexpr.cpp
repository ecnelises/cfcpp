/* cf-test
purpose = "The referenced exception remains readable during constant evaluation."
clauses = ["propagation","expr.const"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <exception>
constexpr int f() {
  auto p = std::make_exception_ptr(42);
  auto b = std::exception_ptr_cast<int>(p);
  if (!b)
    return 1;
  return *b;
}
static_assert(f() == 42);
int main() { return f(); }
