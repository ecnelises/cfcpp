/* cf-test
purpose = "A pointer can designate a writable constinit object at compile time and modify it at run time."
clauses = ["dcl.constinit", "expr.const"]
mode = "run"
result = 42
*/
constinit int n = 40;
constexpr int *address = &n;
static_assert(address == &n);
int main() {
  *address += 2;
  return n;
}
