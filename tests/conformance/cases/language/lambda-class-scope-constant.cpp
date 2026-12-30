/* cf-test
purpose = "Evaluate a member initializer lambda while constructing a constant object."
clauses = ["class.base.init", "expr.const"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  int result = [&] { return n; }();
};
constexpr X x{};
static_assert(x.result == 42);
int main() { return x.result; }
