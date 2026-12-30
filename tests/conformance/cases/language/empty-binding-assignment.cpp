/* cf-test
purpose = "Initialize a value through a reference to uninitialized local storage."
clauses = ["expr.const", "dcl.ref"]
mode = "run"
result = 42
*/
constexpr int assign(int &x) {
  x = 42;
  return x;
}
constexpr int f() {
  int x;
  return assign(x);
}
static_assert(f() == 42);
int main() { return f(); }
