/* cf-test
purpose = "Use the lvalue result of an explicitly called implicit assignment operator"
clauses = ["class.copy.assign", "expr.call"]
mode = "run"
result = 42
*/
struct X { int v; };
constexpr int test() {
  X a{0}, b{40};
  X &ref = a.operator=(b);
  ref.v += 2;
  return a.v;
}
static_assert(test() == 42);
int main() { return test(); }
